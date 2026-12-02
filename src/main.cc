#include <cstddef>
#include <exception>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <utility>

#include "CLI/CLI.hpp"
#include "common_centroid_placement/application/application.h"

int main(int argc, char** argv) {
  try {
    CLI::App cli("Common-centroid placement");
    argv = cli.ensure_utf8(argv);

    std::string input_path;
    std::string output_path;
    std::size_t max_cells = std::numeric_limits<std::size_t>::max();
    std::size_t max_input_bytes = std::numeric_limits<std::size_t>::max();
    cli.add_option("-i,--input", input_path, "Input file");
    cli.add_option("-o,--output", output_path, "Output file");
    cli.add_option("--max-cells", max_cells, "Maximum cells per document");
    cli.add_option("--max-input-bytes", max_input_bytes, "Maximum input bytes");
    CLI11_PARSE(cli, argc, argv);

    std::ifstream input_file;
    std::istream* input = &std::cin;
    if (!input_path.empty()) {
      input_file.open(CLI::to_path(input_path));
      if (!input_file) {
        std::cerr << "failed to open input file: " << input_path << '\n';
        return 1;
      }
      input = &input_file;
    }

    std::ostringstream rendered_output;
    auto result = common_centroid_placement::Run(*input, rendered_output,
                                                 max_cells, max_input_bytes);
    if (!result) {
      std::cerr << result.error() << '\n';
      return 1;
    }

    std::ofstream output_file;
    std::ostream* output = &std::cout;
    if (!output_path.empty()) {
      output_file.open(CLI::to_path(output_path));
      if (!output_file) {
        std::cerr << "failed to open output file: " << output_path << '\n';
        return 1;
      }
      output = &output_file;
    }

    *output << std::move(rendered_output).str();
    output->flush();
    if (!*output) {
      std::cerr << "failed to write output\n";
      return 1;
    }
    if (output_file.is_open()) {
      output_file.close();
      if (!output_file) {
        std::cerr << "failed to close output file\n";
        return 1;
      }
    }
    return 0;
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
