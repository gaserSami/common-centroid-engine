#ifndef COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_OUTPUT_SERIALIZATION_H_
#define COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_OUTPUT_SERIALIZATION_H_

#include <expected>
#include <ostream>
#include <string>
#include <string_view>

#include "common_centroid_placement/output/output.h"

namespace common_centroid_placement::output {

[[nodiscard]] std::expected<void, std::string> Write(const Result& result,
                                                     std::string_view format,
                                                     std::ostream& output);

}  // namespace common_centroid_placement::output

#endif  // COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_OUTPUT_SERIALIZATION_H_
