#ifndef COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_APPLICATION_APPLICATION_H_
#define COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_APPLICATION_APPLICATION_H_

#include <expected>
#include <istream>
#include <ostream>
#include <string>

namespace common_centroid_placement {

[[nodiscard]] std::expected<void, std::string> Run(std::istream& input,
                                                   std::ostream& output);

}  // namespace common_centroid_placement

#endif  // COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_APPLICATION_APPLICATION_H_
