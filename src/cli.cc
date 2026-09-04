#include "common_centroid_placement/cli.h"

#include <utility>

#include "CLI/CLI.hpp"

namespace common_centroid_placement {

CliParseResult ParseCommandLine(int argc, char** argv) {
  CliOptions options;
  CLI::App cli("Common-centroid placement");
  argv = cli.ensure_utf8(argv);
  cli.add_option("-i,--input", options.input, "Input file");
  cli.add_option("-o,--output", options.output, "Output file");
  cli.add_option("-a,--algorithm", options.algorithm, "Placement algorithm");

  try {
    cli.parse(argc, argv);
  } catch (const CLI::ParseError& error) {
    return CliParseResult{.options = std::nullopt,
                          .exit_code = cli.exit(error)};
  }

  return CliParseResult{.options = std::move(options)};
}

}  // namespace common_centroid_placement
