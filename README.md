# Common Centroid Placement

This command-line application parses common-centroid placement cases and writes
each result as CSV, JSON, or XML.

The code keeps its boundaries explicit:

- `input` owns the PEG grammar, parsed types, and input validation.
- `domain` owns device data and placement rules.
- `output` owns output types and serialization.
- `application` maps between those independent layers and orchestrates a run.

CLI11 handles command-line parsing, cpp-peglib handles the custom grammar,
Glaze writes JSON and CSV, and pugixml writes XML. CMake fetches pinned versions
of those dependencies during the first configuration.

## Build

Requires CMake 3.24 or newer and a C++23 compiler.

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## Run

```bash
common_centroid_placement < input.txt
```

```bash
common_centroid_placement -i input.txt -o output.txt
```
