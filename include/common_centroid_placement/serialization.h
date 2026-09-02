#ifndef COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_SERIALIZATION_H_
#define COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_SERIALIZATION_H_

#include <memory>
#include <ostream>
#include <vector>

#include "absl/status/status.h"
#include "common_centroid_placement/model.h"

namespace common_centroid_placement {

// Defines a replaceable strategy for serializing completed cases.
class Serializer {
 public:
  virtual ~Serializer() = default;

  virtual absl::Status Serialize(const std::vector<Case>& cases,
                                 bool include_details,
                                 std::ostream& output) const = 0;
};

class CsvSerializer final : public Serializer {
 public:
  absl::Status Serialize(const std::vector<Case>& cases,
                         bool include_details,
                         std::ostream& output) const override;
};

class XmlSerializer final : public Serializer {
 public:
  absl::Status Serialize(const std::vector<Case>& cases,
                         bool include_details,
                         std::ostream& output) const override;
};

class JsonSerializer final : public Serializer {
 public:
  absl::Status Serialize(const std::vector<Case>& cases,
                         bool include_details,
                         std::ostream& output) const override;
};

// Creates the serializer selected by the output format.
std::unique_ptr<Serializer> MakeSerializer(OutputFormat format);

}  // namespace common_centroid_placement

#endif  // COMMON_CENTROID_PLACEMENT_INCLUDE_COMMON_CENTROID_PLACEMENT_SERIALIZATION_H_
