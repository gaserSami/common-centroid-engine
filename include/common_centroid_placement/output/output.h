#ifndef COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_OUTPUT_OUTPUT_H_
#define COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_OUTPUT_OUTPUT_H_

#include <cstddef>
#include <optional>
#include <string>
#include <vector>

namespace common_centroid_placement {

// The semantic output of the application. This contract is independent of
// JSON, XML, CSV, or any other serialization format.
struct OutputRecord {
  int case_number;
  std::size_t rows;
  std::size_t cols;
  std::size_t row;
  std::size_t column;

  std::string symbol;
  std::optional<std::string> name;
  std::optional<std::string> type;
  std::optional<double> width;
  std::optional<double> length;
  std::optional<int> finger_count;
  std::optional<std::string> dummy_type;
};

using OutputDocument = std::vector<OutputRecord>;

}  // namespace common_centroid_placement

#endif  // COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_OUTPUT_OUTPUT_H_
