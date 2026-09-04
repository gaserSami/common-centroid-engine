#include "common_centroid_placement/application/application.h"
#include "common_centroid_placement/cli.h"

#include <iostream>

#include "absl/status/status.h"

int main(int argc, char** argv) {
  const common_centroid_placement::CliParseResult cli =
      common_centroid_placement::ParseCommandLine(argc, argv);
  if (!cli.options.has_value()) {
    return cli.exit_code;
  }


  common_centroid_placement::MockAlgorithm algorithm;
  const absl::Status status =
      common_centroid_placement::Run(std::cin, algorithm, std::cout);
  if (!status.ok()) {
    std::cerr << status.ToString() << '\n';
    return 1;
  }
  return 0;
}
