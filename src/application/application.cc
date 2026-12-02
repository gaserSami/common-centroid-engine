#include "common_centroid_placement/application/application.h"

#include <cstddef>
#include <expected>
#include <string>
#include <utility>
#include <vector>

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

  std::vector<output::Result> results;
  results.reserve(input_document->cases.size());
  std::size_t total_cells = 0;
  const std::size_t cell_limit =
      input_document->include_details ? kMaxDetailedCells : kMaxCells;
  for (const input::Case& parsed_case : input_document->cases) {
    const Case input_case = ToDomain(parsed_case);
    auto result = Solve(input_case);
    if (!result) return std::unexpected(std::move(result.error()));
    if (result->cells.size() > cell_limit - total_cells) {
      return std::unexpected("document exceeds cell limit");
    }
    total_cells += result->cells.size();

    results.push_back(
        ToOutput(input_case, *result, input_document->include_details));
  }

  return output::Write(results, input_document->output_format, output_stream);
}

}  // namespace common_centroid_placement
