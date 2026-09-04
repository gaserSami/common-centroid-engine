#ifndef COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_OUTPUT_SERIALIZATION_PROFILES_H_
#define COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_OUTPUT_SERIALIZATION_PROFILES_H_

#include <cstddef>
#include <optional>
#include <string>
#include <vector>

#include "common_centroid_placement/output/output.h"
#include "rfl.hpp"

namespace common_centroid_placement::serialization_profiles {

// Current external field schema shared by the standard profiles. The profile
// layer owns external names and structure; OutputDocument remains semantic.
struct Record {
  rfl::Rename<"case", int> case_number;
  std::size_t rows;
  std::size_t cols;
  std::size_t row;
  std::size_t column;

  std::string symbol;
  std::optional<std::string> name;
  std::optional<std::string> type;
  std::optional<double> width;
  std::optional<double> length;
  rfl::Rename<"fingers", std::optional<int>> finger_count;
  rfl::Rename<"dummyType", std::optional<std::string>> dummy_type;
};

using FlatDocument = std::vector<Record>;

struct JsonProfile {
  using Document = FlatDocument;

  static Document Prepare(const OutputDocument& document);
};

struct CsvProfile {
  using Document = FlatDocument;

  static Document Prepare(const OutputDocument& document);
};

// XML requires a single named root object. The wrapper belongs to the XML
// representation profile, not to the semantic OutputDocument.
struct PlacementOutput {
  rfl::Rename<"record", FlatDocument> records;
};

struct XmlProfile {
  using Document = PlacementOutput;

  static Document Prepare(const OutputDocument& document);
};

}  // namespace common_centroid_placement::serialization_profiles

#endif  // COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_OUTPUT_SERIALIZATION_PROFILES_H_
