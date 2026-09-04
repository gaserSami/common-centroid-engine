#ifndef COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_OUTPUT_SERIALIZATION_H_
#define COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_OUTPUT_SERIALIZATION_H_

#include <memory>
#include <ostream>

#include "absl/status/status.h"
#include "common_centroid_placement/output/output.h"
#include "common_centroid_placement/output_format.h"

namespace common_centroid_placement {

// Selects an external representation profile and delegates encoding to the
// corresponding serializer. It depends only on the semantic OutputDocument.
class OutputWriter {
 public:
  virtual ~OutputWriter() = default;

  virtual absl::Status Write(const OutputDocument& document,
                             std::ostream& output) const = 0;
};

std::unique_ptr<OutputWriter> MakeOutputWriter(OutputFormat format);

}  // namespace common_centroid_placement

#endif  // COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_OUTPUT_SERIALIZATION_H_
