#ifndef COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_PLACEMENT_H_
#define COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_PLACEMENT_H_

#include <vector>

#include "absl/status/status.h"
#include "common_centroid_placement/model.h"

namespace common_centroid_placement {

// Defines a replaceable strategy for placing one prepared case.
class Algorithm {
 public:
  virtual ~Algorithm() = default;

  virtual std::vector<Symbol> Place(const Case& input_case) const = 0;
};

// Assigns nearer symmetric cell pairs to alphabetically earlier devices.
class CenterFirstAlgorithm final : public Algorithm {
 public:
  std::vector<Symbol> Place(const Case& input_case) const override;
};

// Prepares and places one case using the selected algorithm.
absl::Status ProcessCase(Case& input_case, const Algorithm& algorithm);

}  // namespace common_centroid_placement

#endif  // COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_PLACEMENT_H_
