#ifndef COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_INPUT_PARSING_H_
#define COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_INPUT_PARSING_H_

#include <istream>

#include "absl/status/statusor.h"
#include "common_centroid_placement/input/input.h"

namespace common_centroid_placement::input {

absl::StatusOr<Document> Parse(std::istream& input);

}  // namespace common_centroid_placement::input

#endif  // COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_INPUT_PARSING_H_
