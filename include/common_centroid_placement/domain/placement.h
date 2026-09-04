#ifndef COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_DOMAIN_PLACEMENT_H_
#define COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_DOMAIN_PLACEMENT_H_

#include <cstddef>
#include <vector>

#include "absl/status/statusor.h"
#include "common_centroid_placement/domain/model.h"

namespace common_centroid_placement {

// Defines a replaceable strategy for placing one prepared case.
class Algorithm {
 public:
  virtual ~Algorithm() = default;

  virtual std::vector<Symbol> Place(const Case& input_case,
                                    std::size_t column_count,
                                    std::size_t dummy_count) const = 0;
};

class MockAlgorithm final : public Algorithm {
 public:
  std::vector<Symbol> Place(const Case& input_case,
                            std::size_t column_count,
                            std::size_t dummy_count) const override;
};

// Solves a validated domain problem using the selected algorithm.
absl::StatusOr<Result> Solve(const Problem& problem,
                             const Algorithm& algorithm);

}  // namespace common_centroid_placement

#endif  // COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_DOMAIN_PLACEMENT_H_
