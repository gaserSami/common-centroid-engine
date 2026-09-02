#include "common_centroid_placement/model.h"

#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>

namespace common_centroid_placement {

Case::Case(int number, std::size_t row_count, std::vector<Device> devices)
    : number_(number),
      row_count_(row_count),
      devices_(std::move(devices)) {
  std::sort(devices_.begin(), devices_.end(),
            [](const Device& left, const Device& right) {
              if (left.is_dummy != right.is_dummy) {
                return !left.is_dummy;
              }
              return left.symbol < right.symbol;
            });

  for (std::size_t index = 0; index < devices_.size(); ++index) {
    device_index_by_symbol_[
        static_cast<unsigned char>(devices_[index].symbol)] = index;
  }
}

const Device& Case::device(Symbol symbol) const {
  return devices_[
      device_index_by_symbol_[static_cast<unsigned char>(symbol)]];
}

void Case::set_dummy_count(std::size_t count) {
  devices_.back().count = count;
}

void Case::set_cells(std::vector<Symbol> cells) {
  cells_ = std::move(cells);
}

}  // namespace common_centroid_placement
