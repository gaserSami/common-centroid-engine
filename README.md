# Common Centroid Engine

A C++23 command-line tool that places symbolic devices in a rectangular grid so every cell matches its 180°-rotated counterpart. It writes compact or per-cell detailed CSV, JSON, or XML. Device dimensions and finger counts are carried as metadata; they do not affect placement. The original engine was developed in September 2026.

## Build and run

Requires CMake 3.24+, Git, network access for the first dependency fetch, and a C++23 compiler with `<format>` support. The pinned dependency revisions are listed in [DEPENDENCIES.md](DEPENDENCIES.md).

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build --output-on-failure
./build/common_centroid_placement -i samples/example-input.txt
```

On Windows, run the executable in `build/Release` with `--config Release`. Input defaults to stdin; output defaults to stdout. Use `-i FILE` and `-o FILE` to select paths. A failed output write returns a nonzero exit status.

## Input

See the independent [two-case input](samples/example-input.txt) and its [JSON output](samples/example-output.json). A document starts with `#OUTPUT_FORMAT=CSV|JSON|XML` and `#INCLUDE_DETAILS=true|false`, followed by one or more cases. Each case has `#CASE=<positive integer>`, `#ROWS=<positive integer>`, `#DEVICES`, one or more rows of `symbol,name,type,count,width,length,fingers`, `#DUMMIES`, and exactly one row of `symbol,name,dummyType`. Blank lines and non-directive `#` comment lines are allowed. A symbol is one printable ASCII character other than `#`, comma, or semicolon, unique within its case. Names and types are nonempty fields without commas, semicolons, or control characters. Fields are not CSV-quoted.

Integers are positive signed 32-bit decimal values (an optional leading `+` is accepted). Dimensions must be finite, positive, and representable as `double`. The parser rejects numeric overflow and underflow. Case numbers are labels and need not be consecutive.

## Placement and implementation

The domain calculates the narrowest grid with the requested row count and enough columns for all real devices, adding one column when needed for an odd-cell center. It rejects counts that cannot be assigned to rotated pairs. Real symbols are ranked lexicographically; the dummy fills the outer region. Each mirrored pair is ranked by squared distance from the center. A binary search counts pairs inside a radius without sorting all cells; equal-distance pairs are selected in row-major order. The one odd-count symbol, if present, occupies the center.

`input` parses and validates the grammar, `domain` places symbols, `application` maps data and runs cases, and `output` serializes the grids. CLI11 parses options, cpp-peglib parses input, Glaze writes CSV/JSON, and pugixml writes XML.

For `G = rows × columns`, `D` device symbols, and `U = (rows−1)² + (columns−1)²`, placement time is approximately `O(D × (G + min(rows, columns) × log U))`; its raw grid needs `O(G + D)` space. Serialization expands each cell into strings or metadata objects and buffers the full document, so actual memory use is substantially higher.

## Benchmarks

Measured on Linux x86-64, Intel Core i5-12400F, GCC 13.3.0, Release build. Each entry is the median of three runs with output directed to `/dev/null`; peak resident memory is the largest of those runs. The program still constructs its output in memory.

| Format | Details | Grid | Cells | Median time | Peak RSS |
|---|---:|---:|---:|---:|---:|
| CSV | no | 1 × 1,000,000 | 1,000,000 | 0.06 s | 73,028 KiB |
| CSV | no | 1,000 × 1,000 | 1,000,000 | 0.04 s | 72,232 KiB |
| CSV | yes | 1 × 100,000 | 100,000 | 0.06 s | 40,320 KiB |
| JSON | yes | 1 × 100,000 | 100,000 | 0.04 s | 63,816 KiB |
| XML | yes | 1 × 100,000 | 100,000 | 0.08 s | 98,888 KiB |

These are throughput examples, not guarantees across compilers, device counts, field lengths, or machines.

## Limits

Input is capped at 4 MiB; names and types at 128 bytes each. A compact document is capped at 1,000,000 cells and a detailed document at 100,000 cells. The grid-distance calculation rejects overflow. The application buffers results and final output, so very long fields and detailed XML remain memory intensive. A failed write can leave a partial output file. JSON emits one object for one case and an array for multiple cases; XML similarly adds a wrapper for multiple cases. Unknown hash-prefixed lines are treated as comments. The tool enforces geometric symmetry, counts, and basic numeric validity; it does not verify circuit matching, process rules, or electrical equivalence.
