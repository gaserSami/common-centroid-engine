#include "common_centroid_placement/domain/placement.h"

#include <cstddef>
#include <limits>
#include <string>
#include <vector>
#include <utility>

#include "absl/status/status.h"
#include "absl/status/statusor.h"
#include "common_centroid_placement/domain/model.h"

namespace common_centroid_placement {
namespace {

struct Preparation {
  std::size_t column_count;
  std::size_t dummy_count;
};

std::size_t DivideRoundingUp(std::size_t value, std::size_t divisor) {
  return value / divisor + (value % divisor != 0);
}

std::size_t CalculateColumnCount(std::size_t row_count,
                                 std::size_t real_device_count) {
  std::size_t column_count =
      DivideRoundingUp(real_device_count, row_count);
  const bool needs_extra_column =
      real_device_count % 2 != 0 &&
      (row_count % 2 == 0 || column_count % 2 == 0);

  if (needs_extra_column) {
    ++column_count;
  }

  return column_count;
}

absl::Status CaseError(const Case& input_case, std::string message) {
  return absl::InvalidArgumentError("case " +
                                    std::to_string(input_case.number()) +
                                    ": " + std::move(message));
}

absl::StatusOr<Preparation> PrepareCase(const Case& input_case) {
  if (input_case.row_count() == 0) {
    return CaseError(input_case, "row count must be positive");
  }

  std::size_t real_device_count = 0;

  for (const Device& device : input_case.devices()) {
    if (!device.is_dummy) {
      if (device.count >
          std::numeric_limits<std::size_t>::max() - real_device_count) {
        return CaseError(input_case, "device count total is out of range");
      }
      real_device_count += device.count;
    }
  }

  const std::size_t column_count =
      CalculateColumnCount(input_case.row_count(), real_device_count);
  if (column_count > std::numeric_limits<std::size_t>::max() /
                         input_case.row_count()) {
    return CaseError(input_case, "grid dimensions are out of range");
  }

  const std::size_t cell_count = input_case.row_count() * column_count;
  const std::vector<Symbol> empty_cells;
  if (cell_count > empty_cells.max_size()) {
    return CaseError(input_case, "grid is too large");
  }
  const std::size_t dummy_count = cell_count - real_device_count;

  std::size_t odd_device_count = dummy_count % 2;
  for (const Device& device : input_case.devices()) {
    if (!device.is_dummy) {
      odd_device_count += device.count % 2;
    }
  }

  if (cell_count % 2 == 0 && odd_device_count != 0) {
    return CaseError(input_case,
                     "an even grid requires every device count to be even");
  }
  if (odd_device_count > 1) {
    return CaseError(
        input_case,
        "an odd grid allows only one device with an odd count");
  }

  return Preparation{
      .column_count = column_count,
      .dummy_count = dummy_count,
  };
}

absl::StatusOr<CaseResult> SolveCase(const Case& input_case,
                                     const Algorithm& algorithm) {
  absl::StatusOr<Preparation> preparation = PrepareCase(input_case);
  if (!preparation.ok()) {
    return preparation.status();
  }

  return CaseResult{
      .column_count = preparation->column_count,
      .cells = algorithm.Place(input_case, preparation->column_count,
                               preparation->dummy_count),
  };
}

}  // namespace

std::vector<Symbol> MockAlgorithm::Place(const Case& input_case,
                                         std::size_t column_count,
                                         std::size_t dummy_count) const {
  (void)dummy_count;
  return std::vector<Symbol>(input_case.row_count() * column_count, 'A');
}

absl::StatusOr<Result> Solve(const Problem& problem,
                             const Algorithm& algorithm) {
  Result result;
  result.cases.reserve(problem.cases.size());

  for (const Case& input_case : problem.cases) {
    absl::StatusOr<CaseResult> case_result = SolveCase(input_case, algorithm);
    if (!case_result.ok()) {
      return case_result.status();
    }
    result.cases.push_back(std::move(*case_result));
  }

  return result;
}

}  // namespace common_centroid_placement
