#include "common_centroid_placement/application/application.h"

#include <cstddef>
#include <expected>
#include <string>
#include <utility>

#include "common_centroid_placement/application/mapping.h"
#include "common_centroid_placement/domain/placement.h"
#include "common_centroid_placement/input/parsing.h"
#include "common_centroid_placement/output/serialization.h"

namespace common_centroid_placement {

std::expected<void, std::string> Run(std::istream& input_stream,
                                     std::ostream& output_stream) {
  auto input_document = input::Parse(input_stream);
  if (!input_document) {
    return std::unexpected(std::move(input_document.error()));
  }

  for (std::size_t i = 0; i < input_document->cases.size(); ++i) {
    const Case input_case = ToDomain(input_document->cases[i]);
    auto result = Solve(input_case);
    if (!result) return std::unexpected(std::move(result.error()));

    auto output_result =
        ToOutput(input_case, *result, input_document->include_details);
    if (!output_result) {
      return std::unexpected(std::move(output_result.error()));
    }

    auto written = output::Write(*output_result, input_document->output_format,
                                 output_stream);
    if (!written) return std::unexpected(std::move(written.error()));
    if (i + 1 < input_document->cases.size()) output_stream << '\n';
  }

  return {};
}

}  // namespace common_centroid_placement
