#ifndef COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_INPUT_INPUT_H_
#define COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_INPUT_INPUT_H_

#include <string>
#include <vector>

#include "common_centroid_placement/output_format.h"

namespace common_centroid_placement::input {

using Symbol = char;

struct Device {
  Symbol symbol = '\0';
  std::string name;
  std::string type;
  int count = 0;
  double width = 0;
  double length = 0;
  int finger_count = 0;
  bool is_dummy = false;
};

struct Case {
  int number = 0;
  int row_count = 0;
  std::vector<Device> devices;
};

struct Document {
  OutputFormat output_format;
  bool include_details = false;
  std::vector<Case> cases;
};

}  // namespace common_centroid_placement::input

#endif  // COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_INPUT_INPUT_H_
