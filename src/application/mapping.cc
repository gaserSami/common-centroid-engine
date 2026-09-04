#include "common_centroid_placement/application/mapping.h"

#include <array>
#include <cstddef>
#include <expected>
#include <format>
#include <limits>
#include <string>
#include <utility>
#include <vector>

namespace common_centroid_placement {

Case ToDomain(const input::Case& input_case) {
  std::vector<Device> devices;
  devices.reserve(input_case.devices.size());

  for (const input::Device& device : input_case.devices) {
    devices.push_back(Device{
        .symbol = device.symbol,
        .name = device.name,
        .type = device.type,
        .count = static_cast<std::size_t>(device.count),
        .width = device.width,
        .length = device.length,
        .finger_count = device.finger_count,
        .is_dummy = device.is_dummy,
    });
  }

  return Case{
      .number = input_case.number,
      .row_count = static_cast<std::size_t>(input_case.row_count),
      .devices = std::move(devices),
  };
}

std::expected<output::Result, std::string> ToOutput(const Case& input_case,
                                                    const CaseResult& result,
                                                    bool include_details) {
  if (result.column_count == 0 ||
      input_case.row_count >
          std::numeric_limits<std::size_t>::max() / result.column_count ||
      result.cells.size() != input_case.row_count * result.column_count) {
    return std::unexpected(
        std::format("case {}: placement dimensions do not match its cells",
                    input_case.number));
  }

  output::Result output_result{
      .case_number = input_case.number,
      .rows = input_case.row_count,
      .cols = result.column_count,
      .grid = output::CompactGrid{},
  };

  if (!include_details) {
    output::CompactGrid grid(output_result.rows,
                             std::vector<std::string>(output_result.cols));
    for (std::size_t i = 0; i < result.cells.size(); ++i) {
      grid[i / output_result.cols][i % output_result.cols] =
          std::string(1, result.cells[i]);
    }
    output_result.grid = std::move(grid);
    return output_result;
  }

  std::array<const Device*, 256> devices_by_symbol{};
  for (const Device& device : input_case.devices) {
    devices_by_symbol[static_cast<unsigned char>(device.symbol)] = &device;
  }

  output::DetailedGrid grid(output_result.rows,
                            std::vector<output::Cell>(output_result.cols));
  for (std::size_t i = 0; i < result.cells.size(); ++i) {
    const Device* device =
        devices_by_symbol[static_cast<unsigned char>(result.cells[i])];
    if (!device) {
      return std::unexpected(
          std::format("case {}: placement contains unknown device symbol '{}'",
                      input_case.number, result.cells[i]));
    }

    output::Cell& cell = grid[i / output_result.cols][i % output_result.cols];
    cell.symbol = std::string(1, device->symbol);
    cell.name = device->name;
    if (device->is_dummy) {
      cell.dummy_type = device->type;
    } else {
      cell.type = device->type;
      cell.width = device->width;
      cell.length = device->length;
      cell.finger_count = device->finger_count;
    }
  }
  output_result.grid = std::move(grid);
  return output_result;
}

}  // namespace common_centroid_placement
