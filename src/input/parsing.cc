#include "common_centroid_placement/input/parsing.h"

#include <any>
#include <cmath>
#include <istream>
#include <iterator>
#include <string>
#include <utility>

#include "absl/status/status.h"
#include "absl/strings/str_cat.h"
#include "absl/strings/strip.h"
#include "peglib.h"

namespace common_centroid_placement::input {
namespace {

constexpr char kGrammar[] = R"(
  Document       <- Gap OutputFormat Gap IncludeDetails Gap Case (Gap Case)* Gap
  Case           <- CaseNumber Gap Rows Gap '#DEVICES' LineEnd Gap
                    Device (Gap Device)* Gap '#DUMMIES' LineEnd Gap Dummy

  OutputFormat   <- '#OUTPUT_FORMAT' '=' Format LineEnd
  IncludeDetails <- '#INCLUDE_DETAILS' '=' Boolean LineEnd
  CaseNumber     <- '#CASE' '=' Integer LineEnd
  Rows           <- '#ROWS' '=' Integer LineEnd

  Device         <- Symbol ',' Field ',' Field ',' Integer ',' Number ',' Number ',' Integer LineEnd
  Dummy          <- Symbol ',' Field ',' Field LineEnd

  Format         <- < 'CSV' / 'XML' / 'JSON' >
  Boolean        <- < 'true' / 'false' >
  Symbol         <- < ![#,\r\n] . >
  Field          <- < [^,\r\n]+ >
  Integer        <- < [+-]? [0-9]+ >
  Number         <- < [+-]? ([0-9]+ ('.' [0-9]*)? / '.' [0-9]+) ([eE] [+-]? [0-9]+)? >

  Gap            <- (LineEnd / Comment)*
  Comment        <- < '#' !Reserved (!LineEnd .)* > LineEnd
  Reserved       <- 'OUTPUT_FORMAT' / 'INCLUDE_DETAILS' / 'CASE' / 'ROWS' / 'DEVICES' / 'DUMMIES'
  LineEnd        <- '\r\n' / '\n' / '\r'

  %whitespace    <- [ \t]*
)";

absl::Status CaseError(int case_number, std::string message) {
  return absl::InvalidArgumentError(
      absl::StrCat("case ", case_number, ": ", std::move(message)));
}

void ConfigureActions(peg::parser& parser) {
  parser["Format"] = [](const peg::SemanticValues& values) {
    if (values.token() == "CSV") return OutputFormat::kCsv;
    if (values.token() == "XML") return OutputFormat::kXml;
    return OutputFormat::kJson;
  };

  parser["Boolean"] = [](const peg::SemanticValues& values) {
    return values.token() == "true";
  };
  parser["Symbol"] = [](const peg::SemanticValues& values) {
    return values.token().front();
  };
  parser["Field"] = [](const peg::SemanticValues& values) {
    return std::string(absl::StripAsciiWhitespace(values.token()));
  };
  parser["Integer"] = [](const peg::SemanticValues& values) {
    return values.token_to_number<int>();
  };
  parser["Number"] = [](const peg::SemanticValues& values) {
    return values.token_to_number<double>();
  };

  parser["Device"] = [](const peg::SemanticValues& values) {
    return Device{
        .symbol = std::any_cast<Symbol>(values[0]),
        .name = std::any_cast<std::string>(values[1]),
        .type = std::any_cast<std::string>(values[2]),
        .count = std::any_cast<int>(values[3]),
        .width = std::any_cast<double>(values[4]),
        .length = std::any_cast<double>(values[5]),
        .finger_count = std::any_cast<int>(values[6]),
    };
  };

  parser["Dummy"] = [](const peg::SemanticValues& values) {
    return Device{
        .symbol = std::any_cast<Symbol>(values[0]),
        .name = std::any_cast<std::string>(values[1]),
        .type = std::any_cast<std::string>(values[2]),
        .is_dummy = true,
    };
  };

  parser["Case"] = [](const peg::SemanticValues& values) {
    return Case{
        .number = std::any_cast<int>(values[0]),
        .row_count = std::any_cast<int>(values[1]),
        .devices = values.transform<Device>(2),
    };
  };

  parser["Document"] = [](const peg::SemanticValues& values) {
    return Document{
        .output_format = std::any_cast<OutputFormat>(values[0]),
        .include_details = std::any_cast<bool>(values[1]),
        .cases = values.transform<Case>(2),
    };
  };
}

absl::Status Validate(const Document& document) {
  for (const Case& input_case : document.cases) {
    if (input_case.number <= 0) {
      return CaseError(input_case.number, "case number must be positive");
    }
    if (input_case.row_count <= 0) {
      return CaseError(input_case.number, "row count must be positive");
    }

    for (const Device& device : input_case.devices) {
      if (device.name.empty() || device.type.empty()) {
        return CaseError(input_case.number,
                         "device name and type must not be empty");
      }
      if (device.is_dummy) continue;
      if (device.count <= 0) {
        return CaseError(input_case.number, "device count must be positive");
      }
      if (!std::isfinite(device.width) || device.width <= 0 ||
          !std::isfinite(device.length) || device.length <= 0) {
        return CaseError(input_case.number,
                         "device dimensions must be positive");
      }
      if (device.finger_count <= 0) {
        return CaseError(input_case.number, "finger count must be positive");
      }
    }
  }

  return absl::OkStatus();
}

}  // namespace

absl::StatusOr<Document> Parse(std::istream& input) {
  std::string text((std::istreambuf_iterator<char>(input)),
                   std::istreambuf_iterator<char>());
  if (input.bad()) return absl::InternalError("failed to read input");
  if (!text.empty() && text.back() != '\n' && text.back() != '\r') {
    text.push_back('\n');
  }

  peg::parser parser(kGrammar);
  if (!parser) return absl::InternalError("invalid built-in input grammar");

  ConfigureActions(parser);

  std::string error;
  parser.set_logger([&error](std::size_t line, std::size_t column,
                             const std::string& message,
                             const std::string&) {
    error = absl::StrCat("line ", line, ", column ", column, ": ", message);
  });

  Document document;
  if (!parser.parse(text, document)) {
    return absl::InvalidArgumentError(error.empty() ? "invalid input" : error);
  }

  absl::Status status = Validate(document);
  if (!status.ok()) return status;
  return document;
}

}  // namespace common_centroid_placement::input
