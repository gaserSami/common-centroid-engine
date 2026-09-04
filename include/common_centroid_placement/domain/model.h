#ifndef COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_DOMAIN_MODEL_H_
#define COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_DOMAIN_MODEL_H_

#include <cstddef>
#include <string>
#include <vector>

namespace common_centroid_placement {

using Symbol = char;

struct Device {
  Symbol symbol = '\0';
  std::string name;
  std::string type;
  std::size_t count = 0;
  double width = 0.0;
  double length = 0.0;
  int finger_count = 0;
  bool is_dummy = false;
};

struct Case {
  int number = 0;
  std::size_t row_count = 0;
  std::vector<Device> devices;
};

struct CaseResult {
  std::size_t column_count = 0;
  std::vector<Symbol> cells;
};

}  // namespace common_centroid_placement

#endif  // COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_DOMAIN_MODEL_H_
