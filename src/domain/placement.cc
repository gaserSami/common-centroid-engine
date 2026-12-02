#include "common_centroid_placement/domain/placement.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <format>
#include <limits>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "common_centroid_placement/domain/model.h"

namespace common_centroid_placement {
namespace {

struct PreparedCase {
  std::size_t row_count;
  std::size_t column_count;
  std::vector<Device> devices;
};

std::size_t DivideRoundingUp(std::size_t value, std::size_t divisor) {
  return value / divisor + (value % divisor != 0);
}

std::size_t CalculateColumnCount(std::size_t row_count,
                                 std::size_t real_device_count) {
  std::size_t column_count = DivideRoundingUp(real_device_count, row_count);
  if (row_count % 2 != 0 && real_device_count % 2 != 0 &&
      column_count % 2 == 0) {
    ++column_count;
  }

  return column_count;
}

std::string CaseError(const Case& input_case, std::string_view message) {
  return std::format("case {}: {}", input_case.number, message);
}

std::expected<PreparedCase, std::string> PrepareCase(const Case& input_case,
                                                     std::size_t max_cells) {
  if (input_case.row_count == 0) {
    return std::unexpected(CaseError(input_case, "row count must be positive"));
  }

  auto devices = input_case.devices;
  if (std::ranges::count(devices, true, &Device::is_dummy) != 1) {
    return std::unexpected(
        CaseError(input_case, "exactly one dummy device is required"));
  }

  std::array<bool, 256> used_symbols{};
  std::size_t real_device_count = 0;
  for (const Device& device : devices) {
    const auto symbol = static_cast<unsigned char>(device.symbol);
    if (std::exchange(used_symbols[symbol], true)) {
      return std::unexpected(CaseError(
          input_case,
          std::format("device symbol '{}' must be unique", device.symbol)));
    }
    if (device.is_dummy) continue;
    if (device.count == 0) {
      return std::unexpected(
          CaseError(input_case, "device count must be positive"));
    }
    if (device.count >
        std::numeric_limits<std::size_t>::max() - real_device_count) {
      return std::unexpected(
          CaseError(input_case, "device count total is out of range"));
    }
    real_device_count += device.count;
  }

  const std::size_t column_count =
      CalculateColumnCount(input_case.row_count, real_device_count);
  if (column_count >
      std::numeric_limits<std::size_t>::max() / input_case.row_count) {
    return std::unexpected(
        CaseError(input_case, "grid dimensions are out of range"));
  }

  const std::size_t cell_count = input_case.row_count * column_count;
  using Distance = std::uint64_t;
  const Distance row_offset = input_case.row_count - 1;
  const Distance column_offset = column_count - 1;
  const Distance maximum = std::numeric_limits<Distance>::max();
  if ((row_offset != 0 && row_offset > maximum / row_offset) ||
      (column_offset != 0 && column_offset > maximum / column_offset) ||
      row_offset * row_offset > maximum - column_offset * column_offset) {
    return std::unexpected(
        CaseError(input_case, "grid distance is out of range"));
  }
  if (cell_count > max_cells) {
    return std::unexpected(CaseError(input_case, "grid exceeds cell limit"));
  }
  if (cell_count > std::vector<Symbol>{}.max_size()) {
    return std::unexpected(CaseError(input_case, "grid is too large"));
  }
  std::ranges::find(devices, true, &Device::is_dummy)->count =
      cell_count - real_device_count;

  const auto odd_device_count = std::ranges::count_if(
      devices, [](const Device& device) { return device.count % 2 != 0; });
  if (odd_device_count > static_cast<std::ptrdiff_t>(cell_count % 2)) {
    return std::unexpected(CaseError(
        input_case, "device counts cannot be arranged symmetrically"));
  }

  std::ranges::sort(devices, [](const Device& left, const Device& right) {
    if (left.is_dummy != right.is_dummy) return !left.is_dummy;
    return left.symbol < right.symbol;
  });

  return PreparedCase{
      .row_count = input_case.row_count,
      .column_count = column_count,
      .devices = std::move(devices),
  };
}

std::vector<Symbol> Place(const PreparedCase& prepared_case) {
  using Distance = std::uint64_t;

  const std::size_t rows = prepared_case.row_count;
  const std::size_t columns = prepared_case.column_count;
  const std::size_t cell_count = rows * columns;
  std::vector<Symbol> cells(cell_count);

  const auto coordinate = [](std::size_t index, std::size_t extent) {
    const Distance position = 2 * static_cast<Distance>(index) + 1;
    const Distance center = static_cast<Distance>(extent);
    return position > center ? position - center : center - position;
  };
  const auto square_root = [](Distance value) {
    Distance root =
        static_cast<Distance>(std::sqrt(static_cast<long double>(value)));
    while (root + 1 <= value / (root + 1)) ++root;
    while (root != 0 && root > value / root) --root;
    return root;
  };

  const std::size_t short_extent = std::min(rows, columns);
  const std::size_t long_extent = std::max(rows, columns);
  const auto pair_count_within = [&](Distance distance) {
    std::size_t cells_within = 0;
    for (std::size_t index = 0; index < short_extent; ++index) {
      const auto short_coordinate = coordinate(index, short_extent);
      const Distance short_distance = short_coordinate * short_coordinate;
      if (short_distance > distance) continue;

      const Distance radius = square_root(distance - short_distance);
      cells_within += static_cast<std::size_t>(std::min<Distance>(
          long_extent, long_extent % 2 != 0 ? 2 * (radius / 2) + 1
                                            : 2 * ((radius + 1) / 2)));
    }
    return (cells_within - cell_count % 2) / 2;
  };

  const auto kth_distance = [&](std::size_t pair_count) {
    Distance low = 0;
    Distance high =
        Distance(rows - 1) * (rows - 1) + Distance(columns - 1) * (columns - 1);
    while (low < high) {
      const Distance middle = low + (high - low) / 2;
      if (pair_count_within(middle) < pair_count) {
        low = middle + 1;
      } else {
        high = middle;
      }
    }
    return low;
  };

  std::size_t remaining_pairs = cell_count / 2;
  for (auto device = prepared_case.devices.rbegin();
       device != prepared_case.devices.rend() && remaining_pairs != 0;
       ++device) {
    const Distance limit = kth_distance(remaining_pairs);
    std::size_t ties =
        remaining_pairs - (limit == 0 ? 0 : pair_count_within(limit - 1));

    for (std::size_t index = 0; index < cell_count / 2; ++index) {
      const auto y = coordinate(index / columns, rows);
      const auto x = coordinate(index % columns, columns);
      const Distance distance = x * x + y * y;
      if (distance < limit || (distance == limit && ties != 0)) {
        cells[index] = cells[cell_count - 1 - index] = device->symbol;
        if (distance == limit) --ties;
      }
    }
    remaining_pairs -= device->count / 2;
  }

  if (cell_count % 2 != 0) {
    const auto odd_device = std::ranges::find_if(
        prepared_case.devices,
        [](const Device& device) { return device.count % 2 != 0; });
    cells[cell_count / 2] = odd_device->symbol;
  }

  return cells;
}

}  // namespace

std::expected<CaseResult, std::string> Solve(const Case& input_case,
                                             std::size_t max_cells) {
  auto prepared_case = PrepareCase(input_case, max_cells);
  if (!prepared_case) {
    return std::unexpected(std::move(prepared_case.error()));
  }

  return CaseResult{
      .column_count = prepared_case->column_count,
      .cells = Place(*prepared_case),
  };
}

}  // namespace common_centroid_placement
