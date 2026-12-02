#ifndef COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_INPUT_PARSING_H_
#define COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_INPUT_PARSING_H_

#include <cstddef>
#include <expected>
#include <istream>
#include <limits>
#include <string>

#include "common_centroid_placement/input/input.h"

namespace common_centroid_placement::input {

[[nodiscard]] std::expected<Document, std::string> Parse(
    std::istream& input,
    std::size_t max_input_bytes = std::numeric_limits<std::size_t>::max());

}  // namespace common_centroid_placement::input

#endif  // COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_INPUT_PARSING_H_
