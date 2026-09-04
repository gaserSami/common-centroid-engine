#ifndef COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_CLI_H_
#define COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_CLI_H_

#include <optional>
#include <string>

namespace common_centroid_placement {

struct CliOptions {
  std::string input;
  std::string output;
  std::string algorithm;
};

struct CliParseResult {
  std::optional<CliOptions> options;
  int exit_code = 0;
};

CliParseResult ParseCommandLine(int argc, char** argv);

}  // namespace common_centroid_placement

#endif  // COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_CLI_H_
