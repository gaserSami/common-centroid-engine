#include "common_centroid_placement/serialization.h"

#include <cstddef>
#include <cstdlib>
#include <locale>
#include <memory>
#include <ostream>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

#include "absl/status/status.h"
#include "common_centroid_placement/model.h"
#include "pugixml.hpp"
#include "rapidjson/ostreamwrapper.h"
#include "rapidjson/prettywriter.h"

namespace common_centroid_placement {
namespace {

absl::Status OutputStatus(const std::ostream& output) {
  if (!output) {
    return absl::InternalError("failed to write output");
  }
  return absl::OkStatus();
}

void WriteCsvField(std::string_view field, bool always_quote,
                   std::ostream& output) {
  const bool needs_quotes = always_quote ||
                            field.find_first_of(",\"\r\n") !=
                                std::string_view::npos;
  if (!needs_quotes) {
    output << field;
    return;
  }

  output << '"';
  for (const char character : field) {
    if (character == '"') {
      output << '"';
    }
    output << character;
  }
  output << '"';
}

std::string DeviceDetails(const Device& device) {
  std::ostringstream details;
  details.imbue(std::locale::classic());
  details << device.symbol << "; " << device.name << "; " << device.type;
  if (!device.is_dummy) {
    details << "; " << device.width << "; " << device.length << "; "
            << device.finger_count;
  }
  return details.str();
}

void WriteJsonString(rapidjson::PrettyWriter<rapidjson::OStreamWrapper>& writer,
                     std::string_view text) {
  writer.String(text.data(), static_cast<rapidjson::SizeType>(text.size()));
}

void WriteJsonDevice(rapidjson::PrettyWriter<rapidjson::OStreamWrapper>& writer,
                     const Device& device) {
  writer.StartObject();
  writer.Key("symbol");
  WriteJsonString(writer, std::string_view(&device.symbol, 1));
  writer.Key("name");
  WriteJsonString(writer, device.name);
  writer.Key("type");
  WriteJsonString(writer, device.type);

  if (!device.is_dummy) {
    writer.Key("width");
    writer.Double(device.width);
    writer.Key("length");
    writer.Double(device.length);
    writer.Key("fingers");
    writer.Int(device.finger_count);
  }
  writer.EndObject();
}

}  // namespace

absl::Status CsvSerializer::Serialize(const std::vector<Case>& cases,
                                      bool include_details,
                                      std::ostream& output) const {
  for (std::size_t case_index = 0; case_index < cases.size(); ++case_index) {
    if (case_index != 0) {
      output << '\n';
    }
    const Case& input_case = cases[case_index];
    output << "CaseNumber," << input_case.number() << '\n'
           << "Rows," << input_case.row_count() << '\n'
           << "Cols," << input_case.column_count() << '\n'
           << "Grid\n";

    for (std::size_t row = 0; row < input_case.row_count(); ++row) {
      for (std::size_t column = 0; column < input_case.column_count();
           ++column) {
        if (column != 0) {
          output << ',';
        }

        const Symbol symbol =
            input_case.cells()[row * input_case.column_count() + column];
        if (include_details) {
          WriteCsvField(DeviceDetails(input_case.device(symbol)), true, output);
        } else {
          WriteCsvField(std::string_view(&symbol, 1), false, output);
        }
      }
      output << '\n';
    }
  }

  return OutputStatus(output);
}

absl::Status XmlSerializer::Serialize(const std::vector<Case>& cases,
                                      bool include_details,
                                      std::ostream& output) const {
  pugi::xml_document document;
  pugi::xml_node results = document.append_child("PlacementResults");

  for (const Case& input_case : cases) {
    pugi::xml_node result = results.append_child("PlacementResult");
    result.append_attribute("case") = input_case.number();
    result.append_attribute("rows") =
        static_cast<unsigned long long>(input_case.row_count());
    result.append_attribute("cols") =
        static_cast<unsigned long long>(input_case.column_count());
    pugi::xml_node grid = result.append_child("Grid");

    for (std::size_t row = 0; row < input_case.row_count(); ++row) {
      pugi::xml_node output_row = grid.append_child("Row");

      if (!include_details) {
        std::string symbols;
        for (std::size_t column = 0; column < input_case.column_count();
             ++column) {
          if (column != 0) {
            symbols += ", ";
          }
          symbols += input_case.cells()[row * input_case.column_count() +
                                        column];
        }
        output_row.text().set(symbols.c_str());
        continue;
      }

      for (std::size_t column = 0; column < input_case.column_count();
           ++column) {
        const Symbol symbol =
            input_case.cells()[row * input_case.column_count() + column];
        const Device& device = input_case.device(symbol);
        pugi::xml_node cell = output_row.append_child("Cell");
        const char symbol_text[] = {device.symbol, '\0'};
        cell.append_attribute("symbol") = symbol_text;
        cell.append_attribute("name") = device.name.c_str();
        cell.append_attribute("type") = device.type.c_str();

        if (!device.is_dummy) {
          cell.append_attribute("width") = device.width;
          cell.append_attribute("length") = device.length;
          cell.append_attribute("fingers") = device.finger_count;
        }
      }
    }
  }

  document.save(output, "  ", pugi::format_default, pugi::encoding_utf8);
  return OutputStatus(output);
}

absl::Status JsonSerializer::Serialize(const std::vector<Case>& cases,
                                       bool include_details,
                                       std::ostream& output) const {
  rapidjson::OStreamWrapper stream(output);
  rapidjson::PrettyWriter<rapidjson::OStreamWrapper> writer(stream);
  writer.SetIndent(' ', 2);
  writer.StartArray();

  for (const Case& input_case : cases) {
    writer.StartObject();
    writer.Key("case");
    writer.Int(input_case.number());
    writer.Key("rows");
    writer.Uint64(input_case.row_count());
    writer.Key("cols");
    writer.Uint64(input_case.column_count());
    writer.Key("grid");
    writer.StartArray();

    for (std::size_t row = 0; row < input_case.row_count(); ++row) {
      writer.StartArray();
      for (std::size_t column = 0; column < input_case.column_count();
           ++column) {
        const Symbol symbol =
            input_case.cells()[row * input_case.column_count() + column];
        if (include_details) {
          WriteJsonDevice(writer, input_case.device(symbol));
        } else {
          WriteJsonString(writer, std::string_view(&symbol, 1));
        }
      }
      writer.EndArray();
    }

    writer.EndArray();
    writer.EndObject();
  }

  writer.EndArray();
  stream.Flush();
  output << '\n';
  return OutputStatus(output);
}

std::unique_ptr<Serializer> MakeSerializer(OutputFormat format) {
  switch (format) {
    case OutputFormat::kCsv:
      return std::make_unique<CsvSerializer>();
    case OutputFormat::kXml:
      return std::make_unique<XmlSerializer>();
    case OutputFormat::kJson:
      return std::make_unique<JsonSerializer>();
  }

  std::abort();
}

}  // namespace common_centroid_placement
