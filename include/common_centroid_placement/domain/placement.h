#ifndef COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_DOMAIN_PLACEMENT_H_
#define COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_DOMAIN_PLACEMENT_H_

#include <expected>
#include <string>

#include "common_centroid_placement/domain/model.h"

namespace common_centroid_placement {

[[nodiscard]] std::expected<CaseResult, std::string> Solve(
    const Case& input_case);

}  // namespace common_centroid_placement

#endif  // COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_DOMAIN_PLACEMENT_H_
