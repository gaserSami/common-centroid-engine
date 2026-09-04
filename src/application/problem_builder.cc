#include "common_centroid_placement/application/problem_builder.h"

#include <vector>
#include <utility>

#include "common_centroid_placement/input/input.h"
#include "common_centroid_placement/domain/model.h"

namespace common_centroid_placement {

Problem BuildProblem(const input::Document& document) {
  Problem problem;
  problem.cases.reserve(document.cases.size());

  for (const input::Case& input_case : document.cases) {
    std::vector<Device> devices;
    devices.reserve(input_case.devices.size());

    for (const input::Device& device : input_case.devices) {
      devices.push_back(Device{
          .symbol = device.symbol,
          .count = device.count,
          .name = device.name,
          .type = device.type,
          .width = device.width,
          .length = device.length,
          .finger_count = device.finger_count,
          .is_dummy = device.is_dummy,
      });
    }

    problem.cases.emplace_back(input_case.number, input_case.row_count,
                               std::move(devices));
  }

  return problem;
}

}  // namespace common_centroid_placement
