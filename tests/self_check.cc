#include <algorithm>
#include <array>
#include <iostream>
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
         (details ? "\n#INCLUDE_DETAILS=true\n" : "\n#INCLUDE_DETAILS=false\n") +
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

ccp::Device Device(char symbol, std::size_t count, bool dummy = false) {
  return {.symbol = symbol, .name = std::string(1, symbol), .type = "unit",
          .count = count, .is_dummy = dummy};
}

bool PlacementProperties() {
  for (std::size_t rows = 1; rows <= 7; ++rows) {
    for (std::size_t m = 1; m <= 4; ++m) {
      for (std::size_t n = 1; n <= 4; ++n) {
        ccp::Case input{.number = 1, .row_count = rows,
                        .devices = {Device('N', n), Device('.', 0, true),
                                    Device('M', m)}};
        const auto result = ccp::Solve(input);
        if (!result) continue;
        const auto& cells = result->cells;
        if (cells.size() != rows * result->column_count ||
            !std::ranges::equal(cells, std::views::reverse(cells)) ||
            std::ranges::count(cells, 'M') != static_cast<long>(m) ||
            std::ranges::count(cells, 'N') != static_cast<long>(n) ||
            std::ranges::count(cells, '.') !=
                static_cast<long>(cells.size() - m - n)) return false;
      }
    }
  }
  return true;
}

}  // namespace

int main() {
  const auto csv = Render(Input("CSV"));
  if (!csv.starts_with("CaseNumber,7\nRows,3\nCols,3\nGrid\n") ||
      csv.find('M') == std::string::npos ||
      csv.find('N') == std::string::npos) return 1;

  const auto xml = Render(Input("XML"));
  if (!xml.starts_with("<PlacementResult case=\"7\" rows=\"3\" cols=\"3\">") ||
      !xml.ends_with("</PlacementResult>\n")) return 1;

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
  return 0;
}
