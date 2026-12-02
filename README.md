# Common Centroid Engine

A C++23 CLI for geometric common-centroid placement in analog IC layouts. It arranges symbolic devices in a rectangular grid with 180° rotational symmetry, then writes CSV, JSON, or XML. Physical dimensions and finger counts are output metadata; they do not change placement. Original development: **September 2026**.

## Build and run

Requires CMake 3.24+, Git, and a C++23 compiler with `<format>`. CMake fetches the exact dependency commits listed in [DEPENDENCIES.md](DEPENDENCIES.md).

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build --output-on-failure
./build/common_centroid_placement -i samples/example-input.txt
```

Input and output default to stdin and stdout; `-i` and `-o` select files. `--max-cells N` limits total output cells across a document, and `--max-input-bytes N` limits input size. Both are optional and unlimited by default. Set them to match the memory budget of the chosen output format.

[Example input](samples/example-input.txt) and [output](samples/example-output.json) show two cases. A document sets `#OUTPUT_FORMAT=CSV|JSON|XML` and `#INCLUDE_DETAILS=true|false`, then lists cases with `#CASE`, `#ROWS`, `#DEVICES`, device rows (`symbol,name,type,count,width,length,fingers`), `#DUMMIES`, and one dummy row (`symbol,name,dummyType`). Symbols must be distinct printable ASCII characters, excluding `#`, comma, and semicolon. Counts, rows, and fingers are positive 32-bit integers; dimensions are finite positive doubles. Device counts must permit mirrored placement.

## Algorithm and architecture

For each case, the domain chooses the fewest columns that can hold all devices while allowing rotational symmetry. It groups cells into mirrored pairs and ranks them by squared distance from the center. Real symbols are placed from the center outward in lexical order, with dummy cells outside; an odd-count symbol takes the center cell. Distance ties use row-major order.

The solver **does not globally sort grid coordinates**. For each symbol, it binary-searches a distance threshold and counts pairs inside a radius by scanning the shorter grid dimension. For `G = rows × columns`, `D` symbols, and `U = (rows−1)² + (columns−1)²`, placement takes approximately `O(D × (G + min(rows, columns) × log U))` time and `O(G)` grid space. It rejects distance arithmetic overflow.

`input` parses and validates, `domain` places, `application` maps and runs cases, and `output` serializes. The program buffers the full result and rendered output, so large detailed grids can need much more memory than the raw grid. It ensures geometric symmetry, not electrical matching or process-rule compliance.

## Reproducible benchmark

Run `scripts/benchmark.sh ./build/common_centroid_placement 25000000` on Linux. The script generates a one-row, one-device compact CSV case and sends output to `/dev/null`; internal rendering still occurs. On an Intel Core i5-12400F with GCC 13.3.0 Release, three runs gave:

| Cells | Times | Median | Highest peak RSS |
|---:|---|---:|---:|
| 1,000,000 | 0.05, 0.04, 0.05 s | 0.05 s | 73,032 KiB |
| 25,000,000 | 1.56, 1.43, 1.27 s | **1.43 s** | **1,731,260 KiB** |

This favorable case has one device and one row; more symbols, longer fields, and detailed output cost more. Use the resource-limit options when running with constrained memory.
