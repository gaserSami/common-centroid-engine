#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>
#include <limits>
#include <ranges>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>

#include "common_centroid_placement/application/application.h"
#include "common_centroid_placement/domain/placement.h"
#include "common_centroid_placement/input/parsing.h"
#include "glaze/json/generic.hpp"

namespace ccp = common_centroid_placement;

namespace {

std::string Input(std::string_view format, bool details = false) {
  return std::string("#OUTPUT_FORMAT=") + std::string(format) +
         (details ? "\n#INCLUDE_DETAILS=true\n"
                  : "\n#INCLUDE_DETAILS=false\n") +
         R"(#CASE=7
#ROWS=3
#DEVICES
M,Core_Unit,NMOS,3,1.25,0.8,2
N,Guard_Unit,PMOS,2,1.5,0.8,1
#DUMMIES
.,Spacer,Guard
)";
}

std::string Render(const std::string& text) {
  std::istringstream input(text);
  std::ostringstream output;
  const auto result = ccp::Run(input, output);
  if (!result) throw std::runtime_error(result.error());
  return output.str();
}

std::string Replace(std::string text, std::string_view from,
                    std::string_view to) {
  const auto position = text.find(from);
  if (position == std::string::npos)
    throw std::logic_error("test input missing");
  text.replace(position, from.size(), to);
  return text;
}

bool ParseFails(
    const std::string& text, std::string_view message,
    std::size_t max_input_bytes = std::numeric_limits<std::size_t>::max()) {
  std::istringstream input(text);
  const auto parsed = ccp::input::Parse(input, max_input_bytes);
  return !parsed && parsed.error().contains(message);
}

ccp::Device Device(char symbol, std::size_t count, bool dummy = false) {
  return {.symbol = symbol,
          .name = std::string(1, symbol),
          .type = "unit",
          .count = count,
          .is_dummy = dummy};
}

bool PlacementProperties() {
  for (std::size_t rows = 1; rows <= 7; ++rows) {
    for (std::size_t m = 1; m <= 4; ++m) {
      for (std::size_t n = 1; n <= 4; ++n) {
        ccp::Case input{
            .number = 1,
            .row_count = rows,
            .devices = {Device('N', n), Device('.', 0, true), Device('M', m)}};
        const auto result = ccp::Solve(input);
        if (!result) continue;
        const auto& cells = result->cells;
        if (cells.size() != rows * result->column_count ||
            !std::ranges::equal(cells, std::views::reverse(cells)) ||
            std::ranges::count(cells, 'M') != static_cast<long>(m) ||
            std::ranges::count(cells, 'N') != static_cast<long>(n) ||
            std::ranges::count(cells, '.') !=
                static_cast<long>(cells.size() - m - n))
          return false;
      }
    }
  }
  return true;
}

}  // namespace

int main() {
  const auto csv = Render(Input("CSV"));
  if (csv != "CaseNumber,7\nRows,3\nCols,3\nGrid\n.,M,.\nN,M,N\n.,M,.\n")
    return 1;

  const auto detailed_csv = Render(Input("CSV", true));
  if (!detailed_csv.contains("\"M;Core_Unit;NMOS;1.25;0.8;2\"") ||
      !detailed_csv.contains("\".;Spacer;Guard\""))
    return 1;

  const auto xml = Render(Input("XML"));
  if (!xml.starts_with("<PlacementResult case=\"7\" rows=\"3\" cols=\"3\">") ||
      !xml.ends_with("</PlacementResult>\n"))
    return 1;
  const auto detailed_xml = Render(Input("XML", true));
  if (!detailed_xml.contains("symbol=\"M\" name=\"Core_Unit\"") ||
      !detailed_xml.contains("symbol=\".\" name=\"Spacer\""))
    return 1;

  glz::generic json;
  if (glz::read_json(json, Render(Input("JSON", true))) ||
      json["case"].as<int>() != 7 || json["grid"].get_array().size() != 3 ||
      json["grid"][1][1]["name"].as<std::string_view>() != "Core_Unit" ||
      json["grid"][0][0]["dummyType"].as<std::string_view>() != "Guard")
    return 1;

  const auto multi = Input("JSON") + R"(#CASE=8
#ROWS=2
#DEVICES
X,Upper,RESISTOR,2,1,1,1
Y,Lower,RESISTOR,2,1,1,1
#DUMMIES
.,Unused,Guard
)";
  if (glz::read_json(json, Render(multi)) || !json.is_array() ||
      json.get_array().size() != 2 || json[1]["case"].as<int>() != 8)
    return 1;

  if (!PlacementProperties()) return 1;

  if (!ParseFails(Replace(Input("CSV"), "N,Guard_Unit", "M,Guard_Unit"),
                  "must be unique"))
    return 1;
  const ccp::Case impossible{.number = 1,
                             .row_count = 2,
                             .devices = {Device('M', 1), Device('.', 0, true)}};
  if (const auto result = ccp::Solve(impossible);
      result || !result.error().contains("cannot be arranged symmetrically"))
    return 1;

  if (Render(Replace(Input("CSV"), "#ROWS=3", "#ROWS=+3")) != csv ||
      Render(Replace(Input("CSV"), "M,Core_Unit,NMOS,3,1.25,0.8,2",
                     "M,Core_Unit,NMOS,+3,+1.25,0.8,+2")) != csv ||
      !ParseFails(Replace(Input("CSV"), "#ROWS=3", "#ROWS=2147483648"),
                  "out of range") ||
      !ParseFails(Replace(Input("CSV"), "NMOS,3", "NMOS,2147483648"),
                  "out of range") ||
      !ParseFails(Replace(Input("CSV"), "1.25", "1e999"), "out of range") ||
      !ParseFails(Replace(Input("CSV"), "1.25", "1e-999"), "out of range"))
    return 1;

  if (!ParseFails(Replace(Input("CSV"), "M,Core_Unit", "é,Core_Unit"),
                  "printable ASCII") ||
      !ParseFails(Replace(Input("CSV"), "M,Core_Unit",
                          std::string("\x01,Core_Unit", 11)),
                  "printable ASCII") ||
      !ParseFails(
          Replace(Input("CSV"), "Core_Unit", std::string("Core\0Unit", 9)),
          "controls") ||
      !ParseFails(Input("CSV"), "input exceeds size limit",
                  Input("CSV").size() - 1) ||
      Render(Replace(Input("CSV"), "Core_Unit", std::string(129, 'A'))) != csv)
    return 1;

  const ccp::Case large_case{
      .number = 1,
      .row_count = 1,
      .devices = {Device('M', 1'000'002), Device('.', 0, true)}};
  if (const auto result = ccp::Solve(large_case, 1'000'000);
      result || !result.error().contains("cell limit"))
    return 1;
  if (const auto result = ccp::Solve(large_case);
      !result || result->cells.size() != 1'000'002)
    return 1;

  if (std::numeric_limits<std::size_t>::max() >
      std::numeric_limits<std::uint32_t>::max()) {
    const ccp::Case too_wide{
        .number = 1,
        .row_count = 1,
        .devices = {Device('M', static_cast<std::size_t>(1ULL << 32) + 2),
                    Device('.', 0, true)}};
    if (const auto result = ccp::Solve(too_wide);
        result || !result.error().contains("distance is out of range"))
      return 1;
  }

  auto large_document = Replace(Input("CSV"), "#ROWS=3", "#ROWS=1");
  large_document = Replace(large_document, "NMOS,3", "NMOS,999998");
  large_document += R"(#CASE=8
#ROWS=1
#DEVICES
X,One,unit,1,1,1,1
#DUMMIES
.,Unused,Guard
)";
  std::istringstream large_input(large_document);
  std::ostringstream large_output;
  const auto large_result = ccp::Run(large_input, large_output, 1'000'000);
  if (large_result || !large_result.error().contains("cell limit")) return 1;

  auto detailed_over_limit =
      Replace(Input("JSON", true), "NMOS,3", "NMOS,100000");
  std::istringstream detailed_input(detailed_over_limit);
  std::ostringstream detailed_output;
  const auto detailed_result =
      ccp::Run(detailed_input, detailed_output, 100'000);
  if (detailed_result || !detailed_result.error().contains("cell limit"))
    return 1;
  detailed_input.clear();
  detailed_input.seekg(0);
  if (!ccp::Run(detailed_input, detailed_output)) return 1;
  return 0;
}
