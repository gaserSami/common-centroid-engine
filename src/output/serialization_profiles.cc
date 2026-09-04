#include "common_centroid_placement/output/serialization_profiles.h"

namespace common_centroid_placement::serialization_profiles {
namespace {

FlatDocument PrepareFlat(const OutputDocument& document) {
  FlatDocument result;
  result.reserve(document.size());

  for (const OutputRecord& record : document) {
    result.push_back(Record{
        .case_number = record.case_number,
        .rows = record.rows,
        .cols = record.cols,
        .row = record.row,
        .column = record.column,
        .symbol = record.symbol,
        .name = record.name,
        .type = record.type,
        .width = record.width,
        .length = record.length,
        .finger_count = record.finger_count,
        .dummy_type = record.dummy_type,
    });
  }

  return result;
}

}  // namespace

JsonProfile::Document JsonProfile::Prepare(const OutputDocument& document) {
  return PrepareFlat(document);
}

CsvProfile::Document CsvProfile::Prepare(const OutputDocument& document) {
  return PrepareFlat(document);
}

XmlProfile::Document XmlProfile::Prepare(const OutputDocument& document) {
  return PlacementOutput{
      .records = PrepareFlat(document),
  };
}

}  // namespace common_centroid_placement::serialization_profiles
