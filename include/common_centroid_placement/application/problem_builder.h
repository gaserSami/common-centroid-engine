#ifndef COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_APPLICATION_PROBLEM_BUILDER_H_
#define COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_APPLICATION_PROBLEM_BUILDER_H_

#include "common_centroid_placement/input/input.h"
#include "common_centroid_placement/domain/model.h"

namespace common_centroid_placement {

// Maps the validated input contract into the representation used by the
// business layer.
Problem BuildProblem(const input::Document& document);

}  // namespace common_centroid_placement

#endif  // COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_APPLICATION_PROBLEM_BUILDER_H_
