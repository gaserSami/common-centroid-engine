#include "common_centroid_placement/output/serialization.h"

#include <expected>
#include <format>
#include <string>
#include <string_view>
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

template <>
struct meta<common_centroid_placement::output::Result> {
  using T = common_centroid_placement::output::Result;
  static constexpr auto value =
      object("case", &T::case_number, "rows", &T::rows, "cols", &T::cols,
             "grid", &T::grid);
};

}  // namespace glz

namespace common_centroid_placement::output {
namespace {

std::expected<void, std::string> OutputStatus(const std::ostream& output) {
  if (!output) return std::unexpected("failed to write output");
  return {};
}

std::expected<void, std::string> WriteJson(const Result& result,
                                           std::ostream& output) {
  std::string text;
  if (glz::write<glz::opts{.prettify = true}>(result, text)) {
    return std::unexpected("failed to serialize JSON");
  }
  output << text;
  return OutputStatus(output);
}

std::expected<void, std::string> WriteCsv(const Result& result,
                                          std::ostream& output) {
  std::vector<std::vector<std::string>> rows = {
      {"CaseNumber", std::to_string(result.case_number)},
      {"Rows", std::to_string(result.rows)},
      {"Cols", std::to_string(result.cols)},
      {"Grid"},
  };

  if (const auto* grid = std::get_if<CompactGrid>(&result.grid)) {
    rows.insert(rows.end(), grid->begin(), grid->end());
  } else {
    for (const auto& source_row : std::get<DetailedGrid>(result.grid)) {
      auto& row = rows.emplace_back();
      for (const Cell& cell : source_row) {
        row.push_back(cell.dummy_type
                          ? std::format("{};{};{}", cell.symbol, cell.name,
                                        *cell.dummy_type)
                          : std::format("{};{};{};{};{};{}", cell.symbol,
                                        cell.name, cell.type.value(),
                                        cell.width.value(), cell.length.value(),
                                        cell.finger_count.value()));
      }
    }
  }

  std::string text;
  if (glz::write<glz::opts_csv{.use_headers = false}>(rows, text)) {
    return std::unexpected("failed to serialize CSV");
  }
  output << text;
  return OutputStatus(output);
}

std::expected<void, std::string> WriteXml(const Result& result,
                                          std::ostream& output) {
  pugi::xml_document document;
  auto root = document.append_child("PlacementResult");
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

  document.save(output, "  ",
                pugi::format_default | pugi::format_no_declaration);
  return OutputStatus(output);
}

}  // namespace

std::expected<void, std::string> Write(const Result& result,
                                       std::string_view format,
                                       std::ostream& output) {
  if (format == "CSV") return WriteCsv(result, output);
  if (format == "XML") return WriteXml(result, output);
  if (format == "JSON") return WriteJson(result, output);
  return std::unexpected("unsupported output format");
}

}  // namespace common_centroid_placement::output
