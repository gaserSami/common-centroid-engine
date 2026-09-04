#include "common_centroid_placement/output/serialization.h"

#include <cstdlib>
#include <memory>
#include <ostream>

#include "absl/status/status.h"
#include "common_centroid_placement/output/serialization_profiles.h"
#include "rfl/csv.hpp"
#include "rfl/json.hpp"
#include "rfl/xml.hpp"

namespace common_centroid_placement {
namespace {

namespace profiles = serialization_profiles;

absl::Status OutputStatus(const std::ostream& output) {
  return output ? absl::OkStatus()
                : absl::InternalError("failed to write output");
}

class JsonSerializer {
 public:
  absl::Status Serialize(const profiles::JsonProfile::Document& document,
                         std::ostream& output) const {
    rfl::json::write(document, output);
    return OutputStatus(output);
  }
};

class CsvSerializer {
 public:
  absl::Status Serialize(const profiles::CsvProfile::Document& document,
                         std::ostream& output) const {
    rfl::csv::write(document, output);
    return OutputStatus(output);
  }
};

class XmlSerializer {
 public:
  absl::Status Serialize(const profiles::XmlProfile::Document& document,
                         std::ostream& output) const {
    rfl::xml::write(document, output);
    return OutputStatus(output);
  }
};

template <typename Profile, typename Serializer>
class ProfiledOutputWriter final : public OutputWriter {
 public:
  absl::Status Write(const OutputDocument& document,
                     std::ostream& output) const override {
    const auto representation = Profile::Prepare(document);
    return Serializer{}.Serialize(representation, output);
  }
};

using JsonOutputWriter =
    ProfiledOutputWriter<profiles::JsonProfile, JsonSerializer>;
using CsvOutputWriter =
    ProfiledOutputWriter<profiles::CsvProfile, CsvSerializer>;
using XmlOutputWriter =
    ProfiledOutputWriter<profiles::XmlProfile, XmlSerializer>;

}  // namespace

std::unique_ptr<OutputWriter> MakeOutputWriter(OutputFormat format) {
  switch (format) {
    case OutputFormat::kCsv:
      return std::make_unique<CsvOutputWriter>();
    case OutputFormat::kXml:
      return std::make_unique<XmlOutputWriter>();
    case OutputFormat::kJson:
      return std::make_unique<JsonOutputWriter>();
  }

  std::abort();
}

}  // namespace common_centroid_placement
