#ifndef COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_OUTPUT_OUTPUT_H_
#define COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_OUTPUT_OUTPUT_H_

#include <cstddef>
#include <optional>
#include <string>
#include <variant>
#include <vector>

namespace common_centroid_placement::output {

struct Cell {
  std::string symbol;
  std::string name;
  std::optional<std::string> type;
  std::optional<double> width;
  std::optional<double> length;
  std::optional<int> finger_count;
  std::optional<std::string> dummy_type;
};

using CompactGrid = std::vector<std::vector<std::string>>;
using DetailedGrid = std::vector<std::vector<Cell>>;
using Grid = std::variant<CompactGrid, DetailedGrid>;

struct Result {
  int case_number = 0;
  std::size_t rows = 0;
  std::size_t cols = 0;
  Grid grid;
};

}  // namespace common_centroid_placement::output

#endif  // COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_OUTPUT_OUTPUT_H_
