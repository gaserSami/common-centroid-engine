#include "common_centroid_placement/application.h"

#include <memory>

#include "absl/status/status.h"
#include "absl/status/statusor.h"
#include "common_centroid_placement/parsing.h"
#include "common_centroid_placement/serialization.h"

namespace common_centroid_placement {

absl::Status Run(std::istream& input, const Algorithm& algorithm,
                 std::ostream& output) {
  absl::StatusOr<ParsedInput> parsed_input = Parse(input);
  if (!parsed_input.ok()) {
    return parsed_input.status();
  }

  for (Case& input_case : parsed_input->cases) {
    const absl::Status status = ProcessCase(input_case, algorithm);
    if (!status.ok()) {
      return status;
    }
  }

  const std::unique_ptr<Serializer> serializer =
      MakeSerializer(parsed_input->output_format);
  return serializer->Serialize(parsed_input->cases,
                               parsed_input->include_details, output);
}

}  // namespace common_centroid_placement
