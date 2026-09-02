#include "common_centroid_placement/placement.h"

#include <cmath>
#include <cstddef>
#include <limits>
#include <queue>
#include <string>
#include <vector>

#include "absl/status/status.h"
#include "common_centroid_placement/model.h"

namespace common_centroid_placement {
namespace {

struct CellPair {
  std::size_t first;
  std::size_t second;
  double distance_from_center;
  double row_distance_from_center;
};

struct FartherFromCenter {
  bool operator()(const CellPair& left, const CellPair& right) const {
    if (left.distance_from_center != right.distance_from_center) {
      return left.distance_from_center > right.distance_from_center;
    }

    if (left.row_distance_from_center != right.row_distance_from_center) {
      return left.row_distance_from_center > right.row_distance_from_center;
    }

    return left.first > right.first;
  }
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

absl::Status PrepareCase(Case& input_case) {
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
  if (cell_count > input_case.cells().max_size()) {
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

  input_case.set_column_count(column_count);
  input_case.set_dummy_count(dummy_count);
  return absl::OkStatus();
}

}  // namespace

std::vector<Symbol> CenterFirstAlgorithm::Place(const Case& input_case) const {
  const std::size_t cell_count =
      input_case.row_count() * input_case.column_count();
  const double center_row = (input_case.row_count() - 1) / 2.0;
  const double center_column = (input_case.column_count() - 1) / 2.0;

  std::priority_queue<CellPair, std::vector<CellPair>, FartherFromCenter>
      closest_pairs;

  for (std::size_t first = 0; first < cell_count / 2; ++first) {
    const std::size_t row = first / input_case.column_count();
    const std::size_t column = first % input_case.column_count();

    closest_pairs.push({
        first,
        cell_count - 1 - first,
        std::hypot(row - center_row, column - center_column),
        std::abs(row - center_row),
    });
  }

  std::vector<Symbol> cells(cell_count);

  if (cell_count % 2 != 0) {
    for (const Device& device : input_case.devices()) {
      if (device.count % 2 != 0) {
        cells[cell_count / 2] = device.symbol;
        break;
      }
    }
  }

  for (const Device& device : input_case.devices()) {
    for (std::size_t pair_count = device.count / 2; pair_count > 0;
         --pair_count) {
      const CellPair closest_pair = closest_pairs.top();
      closest_pairs.pop();
      cells[closest_pair.first] = device.symbol;
      cells[closest_pair.second] = device.symbol;
    }
  }

  return cells;
}

absl::Status ProcessCase(Case& input_case, const Algorithm& algorithm) {
  const absl::Status status = PrepareCase(input_case);
  if (!status.ok()) {
    return status;
  }
  input_case.set_cells(algorithm.Place(input_case));
  return absl::OkStatus();
}

}  // namespace common_centroid_placement
