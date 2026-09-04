#ifndef COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_APPLICATION_APPLICATION_H_
#define COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_APPLICATION_APPLICATION_H_

#include <istream>
#include <ostream>

#include "absl/status/status.h"
#include "common_centroid_placement/domain/placement.h"

namespace common_centroid_placement {

// Coordinates parsing, placement, and document serialization.
absl::Status Run(std::istream& input, const Algorithm& algorithm,
                 std::ostream& output);

}  // namespace common_centroid_placement

#endif  // COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_APPLICATION_APPLICATION_H_
