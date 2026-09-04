#ifndef COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_APPLICATION_MAPPING_H_
#define COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_APPLICATION_MAPPING_H_

#include "common_centroid_placement/domain/model.h"
#include "common_centroid_placement/input/input.h"
#include "common_centroid_placement/output/output.h"

namespace common_centroid_placement {

[[nodiscard]] Case ToDomain(const input::Case& input_case);
[[nodiscard]] output::Result ToOutput(const Case& input_case,
                                      const CaseResult& result,
                                      bool include_details);

}  // namespace common_centroid_placement

#endif  // COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_APPLICATION_MAPPING_H_
