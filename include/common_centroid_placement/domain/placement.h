#ifndef COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_DOMAIN_PLACEMENT_H_
#define COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_DOMAIN_PLACEMENT_H_

#include <cstddef>
#include <expected>
#include <string>

#include "common_centroid_placement/domain/model.h"

namespace common_centroid_placement {

inline constexpr std::size_t kMaxCells = 1'000'000;
inline constexpr std::size_t kMaxDetailedCells = 100'000;

[[nodiscard]] std::expected<CaseResult, std::string> Solve(
    const Case& input_case);

}  // namespace common_centroid_placement

#endif  // COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_DOMAIN_PLACEMENT_H_
