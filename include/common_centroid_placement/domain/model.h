#ifndef COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_DOMAIN_MODEL_H_
#define COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_DOMAIN_MODEL_H_

#include <array>
#include <cstddef>
#include <string>
#include <vector>

namespace common_centroid_placement {

using Symbol = char;

struct Device {
  Symbol symbol = '\0';
  std::size_t count = 0;
  std::string name;
  std::string type;
  double width = 0;
  double length = 0;
  int finger_count = 0;
  bool is_dummy = false;
};

class Case {
 public:
  Case(int number, std::size_t row_count, std::vector<Device> devices);
  Case(const Case&) = default;
  Case& operator=(const Case&) = default;
  Case(Case&&) noexcept = default;
  Case& operator=(Case&&) noexcept = default;

  int number() const { return number_; }
  std::size_t row_count() const { return row_count_; }
  const std::vector<Device>& devices() const { return devices_; }
  const Device& device(Symbol symbol) const;

 private:
  int number_;
  std::size_t row_count_;
  std::vector<Device> devices_;
  std::array<std::size_t, 256> device_index_by_symbol_{};
};

struct Problem {
  std::vector<Case> cases;
};

struct CaseResult {
  std::size_t column_count;
  std::vector<Symbol> cells;
};

struct Result {
  std::vector<CaseResult> cases;
};

}  // namespace common_centroid_placement

#endif  // COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_DOMAIN_MODEL_H_
