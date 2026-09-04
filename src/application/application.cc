#include "common_centroid_placement/application/application.h"

#include <memory>

#include "absl/status/status.h"
#include "absl/status/statusor.h"
#include "common_centroid_placement/input/input.h"
#include "common_centroid_placement/domain/model.h"
#include "common_centroid_placement/output/output_mapping.h"
#include "common_centroid_placement/input/parsing.h"
#include "common_centroid_placement/application/problem_builder.h"
#include "common_centroid_placement/output/serialization.h"

namespace common_centroid_placement {

absl::Status Run(std::istream& input_stream, const Algorithm& algorithm,
                 std::ostream& output_stream) {
  absl::StatusOr<input::Document> input_document = input::Parse(input_stream);
  if (!input_document.ok()) {
    return input_document.status();
  }

  const Problem problem = BuildProblem(*input_document);

  absl::StatusOr<Result> result = Solve(problem, algorithm);
  if (!result.ok()) {
    return result.status();
  }

  const OutputDocument output_document = PrepareOutput(
      problem, *result,
      {.include_details = input_document->include_details});
  const std::unique_ptr<OutputWriter> writer =
      MakeOutputWriter(input_document->output_format);
  return writer->Write(output_document, output_stream);
}

}  // namespace common_centroid_placement
