#ifndef COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_PARSING_H_
#define COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_PARSING_H_

#include <istream>
#include <vector>

#include "absl/status/statusor.h"
#include "common_centroid_placement/model.h"

namespace common_centroid_placement {

// Contains the application settings and cases parsed from one input document.
struct ParsedInput {
  OutputFormat output_format;
  bool include_details;
  std::vector<Case> cases;
};

absl::StatusOr<ParsedInput> Parse(std::istream& input);

}  // namespace common_centroid_placement

#endif  // COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_PARSING_H_
