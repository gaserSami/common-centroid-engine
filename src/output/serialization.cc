#include "common_centroid_placement/output/serialization.h"

#include <cstddef>
#include <cstdint>
#include <expected>
#include <format>
#include <iomanip>
#include <ostream>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <variant>
#include <vector>

#include "glaze/core/reflect.hpp"
#include "glaze/csv/write.hpp"
#include "glaze/json/write.hpp"
#include "pugixml.hpp"

namespace glz {

template <>
struct meta<common_centroid_placement::output::Cell> {
  using T = common_centroid_placement::output::Cell;
  static constexpr auto value =
      object("symbol", &T::symbol, "name", &T::name, "type", &T::type, "width",
             &T::width, "length", &T::length, "fingers", &T::finger_count,
             "dummyType", &T::dummy_type);
};

}  // namespace glz

namespace common_centroid_placement::output {
namespace {

std::expected<void, std::string> OutputStatus(const std::ostream& output) {
  if (!output) return std::unexpected("failed to write output");
  return {};
}

struct PrettyJsonOptions : glz::opts {
  bool prettify = true;
  std::uint8_t indentation_width = 2;
};

template <typename Grid>
std::expected<std::string, std::string> SerializeJsonDocument(
    const Result& result, const Grid& grid) {
  const auto document =
      glz::obj{"case", result.case_number, "rows", result.rows,
               "cols", result.cols,        "grid", grid};
  std::string text;
  if (glz::write<PrettyJsonOptions{}>(document, text)) {
    return std::unexpected("failed to serialize JSON");
  }
  return text;
}

std::expected<std::string, std::string> SerializeJson(const Result& result) {
  if (const auto* compact = std::get_if<CompactGrid>(&result.grid)) {
    std::vector<glz::raw_json> rows;
    rows.reserve(compact->size());
    for (const auto& row : *compact) {
      auto text = glz::write_json(row);
      if (!text) return std::unexpected("failed to serialize JSON");
      rows.emplace_back(std::move(*text));
    }
    return SerializeJsonDocument(result, rows);
  }

  std::vector<std::vector<glz::raw_json>> rows;
  for (const auto& source_row : std::get<DetailedGrid>(result.grid)) {
    auto& row = rows.emplace_back();
    row.reserve(source_row.size());
    for (const Cell& cell : source_row) {
      auto text = glz::write_json(cell);
      if (!text) return std::unexpected("failed to serialize JSON");
      row.emplace_back(std::move(*text));
    }
  }
  return SerializeJsonDocument(result, rows);
}

void WriteIndented(std::string_view text, std::ostream& output) {
  output << "  ";
  for (const char character : text) {
    output.put(character);
    if (character == '\n') output << "  ";
  }
}

std::expected<void, std::string> WriteJson(std::span<const Result> results,
                                           std::ostream& output) {
  if (results.size() == 1) {
    auto text = SerializeJson(results.front());
    if (!text) return std::unexpected(std::move(text.error()));
    output << *text;
    return OutputStatus(output);
  }

  output << "[\n";
  for (std::size_t index = 0; index < results.size(); ++index) {
    auto text = SerializeJson(results[index]);
    if (!text) return std::unexpected(std::move(text.error()));
    WriteIndented(*text, output);
    output << (index + 1 < results.size() ? ",\n" : "\n");
  }
  output << ']';
  return OutputStatus(output);
}

std::expected<void, std::string> WriteCsv(const Result& result,
                                          std::ostream& output) {
  if (const auto* compact = std::get_if<CompactGrid>(&result.grid)) {
    std::vector<std::vector<std::string>> rows = {
        {"CaseNumber", std::to_string(result.case_number)},
        {"Rows", std::to_string(result.rows)},
        {"Cols", std::to_string(result.cols)},
        {"Grid"},
    };
    rows.insert(rows.end(), compact->begin(), compact->end());

    std::string text;
    if (glz::write<glz::opts_csv{.use_headers = false}>(rows, text)) {
      return std::unexpected("failed to serialize CSV");
    }
    output << text;
    return OutputStatus(output);
  }

  output << std::format("CaseNumber,{}\nRows,{}\nCols,{}\nGrid\n",
                        result.case_number, result.rows, result.cols);
  for (const auto& row : std::get<DetailedGrid>(result.grid)) {
    for (std::size_t column = 0; column < row.size(); ++column) {
      if (column != 0) output.put(',');
      const Cell& cell = row[column];
      const std::string field =
          cell.dummy_type
              ? std::format("{};{};{}", cell.symbol, cell.name,
                            *cell.dummy_type)
              : std::format("{};{};{};{};{};{}", cell.symbol, cell.name,
                            cell.type.value(), cell.width.value(),
                            cell.length.value(), cell.finger_count.value());
      output << std::quoted(field, '"', '"');
    }
    output.put('\n');
  }
  return OutputStatus(output);
}

void AppendXml(const Result& result, pugi::xml_node parent) {
  auto root = parent.append_child("PlacementResult");
  root.append_attribute("case") = result.case_number;
  root.append_attribute("rows") = result.rows;
  root.append_attribute("cols") = result.cols;
  auto grid = root.append_child("Grid");

  if (const auto* compact = std::get_if<CompactGrid>(&result.grid)) {
    for (const auto& source_row : *compact) {
      std::string row;
      for (const std::string& cell : source_row) {
        if (!row.empty()) row += ',';
        row += cell;
      }
      grid.append_child("Row").text().set(row.c_str());
    }
  } else {
    for (const auto& source_row : std::get<DetailedGrid>(result.grid)) {
      auto row = grid.append_child("Row");
      for (const Cell& cell : source_row) {
        auto node = row.append_child("Cell");
        node.append_attribute("symbol") = cell.symbol.c_str();
        node.append_attribute("name") = cell.name.c_str();
        if (cell.type) node.append_attribute("type") = cell.type->c_str();
        if (cell.width) node.append_attribute("width") = *cell.width;
        if (cell.length) node.append_attribute("length") = *cell.length;
        if (cell.finger_count) {
          node.append_attribute("fingers") = *cell.finger_count;
        }
        if (cell.dummy_type) {
          node.append_attribute("dummyType") = cell.dummy_type->c_str();
        }
      }
    }
  }
}

std::expected<void, std::string> WriteXml(std::span<const Result> results,
                                          std::ostream& output) {
  pugi::xml_document document;
  pugi::xml_node parent = document;
  if (results.size() > 1) parent = document.append_child("PlacementResults");
  for (const Result& result : results) AppendXml(result, parent);

  document.save(output, "  ",
                pugi::format_default | pugi::format_no_declaration);
  return OutputStatus(output);
}

std::expected<void, std::string> WriteCsv(std::span<const Result> results,
                                          std::ostream& output) {
  for (std::size_t index = 0; index < results.size(); ++index) {
    if (auto written = WriteCsv(results[index], output); !written) {
      return written;
    }
    if (index + 1 < results.size()) output.put('\n');
  }
  return OutputStatus(output);
}

}  // namespace

std::expected<void, std::string> Write(std::span<const Result> results,
                                       std::string_view format,
                                       std::ostream& output) {
  if (format == "CSV") return WriteCsv(results, output);
  if (format == "XML") return WriteXml(results, output);
  if (format == "JSON") return WriteJson(results, output);
  return std::unexpected("unsupported output format");
}

}  // namespace common_centroid_placement::output
