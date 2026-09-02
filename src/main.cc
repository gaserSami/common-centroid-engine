#include "common_centroid_placement/application.h"

#include <iostream>

#include "absl/status/status.h"

int main() {
  common_centroid_placement::CenterFirstAlgorithm algorithm;
  const absl::Status status =
      common_centroid_placement::Run(std::cin, algorithm, std::cout);
  if (!status.ok()) {
    std::cerr << status.ToString() << '\n';
    return 1;
  }
  return 0;
}
