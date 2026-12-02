#ifndef COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_APPLICATION_APPLICATION_H_
#define COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_APPLICATION_APPLICATION_H_

#include <cstddef>
#include <expected>
#include <istream>
#include <limits>
#include <ostream>
#include <string>

namespace common_centroid_placement {

[[nodiscard]] std::expected<void, std::string> Run(
    std::istream& input, std::ostream& output,
    std::size_t max_cells = std::numeric_limits<std::size_t>::max(),
    std::size_t max_input_bytes = std::numeric_limits<std::size_t>::max());

}  // namespace common_centroid_placement

#endif  // COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_APPLICATION_APPLICATION_H_
