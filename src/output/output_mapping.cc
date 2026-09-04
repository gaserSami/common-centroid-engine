#include "common_centroid_placement/output/output_mapping.h"

#include <cstddef>
#include <string>

#include "common_centroid_placement/domain/model.h"

namespace common_centroid_placement {
namespace {

OutputRecord ToOutput(const Case& input_case, const CaseResult& result,
                      std::size_t row, std::size_t column,
                      bool include_details) {
  const Symbol symbol = result.cells[row * result.column_count + column];
  const Device& device = input_case.device(symbol);

  OutputRecord output{
      .case_number = input_case.number(),
      .rows = input_case.row_count(),
      .cols = result.column_count,
      .row = row,
      .column = column,
      .symbol = std::string(1, symbol),
  };

  if (!include_details) {
    return output;
  }

  output.name = device.name;
  if (device.is_dummy) {
    output.dummy_type = device.type;
  } else {
    output.type = device.type;
    output.width = device.width;
    output.length = device.length;
    output.finger_count = device.finger_count;
  }

  return output;
}

}  // namespace

OutputDocument PrepareOutput(const Problem& problem, const Result& result,
                             OutputOptions options) {
  OutputDocument output;

  for (std::size_t case_index = 0; case_index < problem.cases.size();
       ++case_index) {
    const Case& input_case = problem.cases[case_index];
    const CaseResult& case_result = result.cases[case_index];

    for (std::size_t row = 0; row < input_case.row_count(); ++row) {
      for (std::size_t column = 0; column < case_result.column_count;
           ++column) {
        output.push_back(ToOutput(input_case, case_result, row, column,
                                  options.include_details));
      }
    }
  }

  return output;
}

}  // namespace common_centroid_placement
