#ifndef COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_OUTPUT_OUTPUT_MAPPING_H_
#define COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_OUTPUT_OUTPUT_MAPPING_H_

#include "common_centroid_placement/domain/model.h"
#include "common_centroid_placement/output/output.h"

namespace common_centroid_placement {

struct OutputOptions {
  bool include_details = false;
};

// Maps the business problem and its result into the semantic output contract.
OutputDocument PrepareOutput(const Problem& problem, const Result& result,
                             OutputOptions options);

}  // namespace common_centroid_placement

#endif  // COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_OUTPUT_OUTPUT_MAPPING_H_
