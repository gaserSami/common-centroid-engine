#include "common_centroid_placement/input/parsing.h"

#include <algorithm>
#include <any>
#include <array>
#include <charconv>
#include <cmath>
#include <cstddef>
#include <expected>
#include <format>
#include <istream>
#include <ranges>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>
#include <utility>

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
  Dummy          <- Symbol ',' Field ',' Field LineEnd?

  Format         <- < 'CSV' / 'XML' / 'JSON' >
  Boolean        <- < 'true' / 'false' >
  Symbol         <- < ![#;,\r\n] . >
  Field          <- < [^,;\r\n]+ >
  Integer        <- < [+-]? [0-9]+ >
  Number         <- < [+-]? ([0-9]+ ('.' [0-9]*)? / '.' [0-9]+) ([eE] [+-]? [0-9]+)? >

  ~Gap           <- (LineEnd / Comment)*
  Comment        <- < '#' !Reserved (!LineEnd .)* > LineEnd
  Reserved       <- 'OUTPUT_FORMAT' / 'INCLUDE_DETAILS' / 'CASE' / 'ROWS' / 'DEVICES' / 'DUMMIES'
  ~LineEnd       <- '\r\n' / '\n' / '\r'

  %whitespace    <- [ \t]*
)";

std::string Trim(std::string_view text) {
  const auto first = text.find_first_not_of(" \t");
  if (first == std::string_view::npos) return {};
  const auto last = text.find_last_not_of(" \t");
  return std::string(text.substr(first, last - first + 1));
}

std::string CaseError(int case_number, std::string_view message) {
  return std::format("case {}: {}", case_number, message);
}

template <typename Number>
Number ParseNumber(std::string_view text) {
  if (text.starts_with('+')) text.remove_prefix(1);
  Number value{};
  const auto [end, error] =
      std::from_chars(text.data(), text.data() + text.size(), value);
  if (error != std::errc{} || end != text.data() + text.size()) {
    throw std::invalid_argument("numeric value is out of range");
  }
  return value;
}

void ConfigureActions(peg::parser& parser) {
  parser["Format"] = [](const peg::SemanticValues& values) {
    return values.token_to_string();
  };
  parser["Boolean"] = [](const peg::SemanticValues& values) {
    return values.token() == "true";
  };
  parser["Symbol"] = [](const peg::SemanticValues& values) {
    return values.token().front();
  };
  parser["Field"] = [](const peg::SemanticValues& values) {
    return Trim(values.token());
  };
  parser["Integer"] = [](const peg::SemanticValues& values) {
    return ParseNumber<int>(values.token());
  };
  parser["Number"] = [](const peg::SemanticValues& values) {
    return ParseNumber<double>(values.token());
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
        .output_format = std::any_cast<std::string>(values[0]),
        .include_details = std::any_cast<bool>(values[1]),
        .cases = values.transform<Case>(2),
    };
  };
}

std::expected<void, std::string> Validate(const Document& document) {
  for (const Case& input_case : document.cases) {
    if (input_case.number <= 0) {
      return std::unexpected(
          CaseError(input_case.number, "case number must be positive"));
    }
    if (input_case.row_count <= 0) {
      return std::unexpected(
          CaseError(input_case.number, "row count must be positive"));
    }

    std::array<bool, 256> used_symbols{};
    for (const Device& device : input_case.devices) {
      const auto symbol = static_cast<unsigned char>(device.symbol);
      if (symbol < '!' || symbol > '~') {
        return std::unexpected(CaseError(
            input_case.number, "device symbols must be printable ASCII"));
      }
      if (std::exchange(used_symbols[symbol], true)) {
        return std::unexpected(CaseError(
            input_case.number,
            std::format("device symbol '{}' must be unique", device.symbol)));
      }
      if (device.name.empty() || device.type.empty()) {
        return std::unexpected(CaseError(
            input_case.number, "device name and type must not be empty"));
      }
      if (device.name.size() > 128 || device.type.size() > 128) {
        return std::unexpected(CaseError(
            input_case.number, "device fields exceed length limit"));
      }
      const auto has_control = [](const std::string& text) {
        return std::ranges::any_of(text, [](unsigned char character) {
          return character < ' ' || character == 0x7f;
        });
      };
      if (has_control(device.name) || has_control(device.type)) {
        return std::unexpected(CaseError(
            input_case.number, "device fields must not contain controls"));
      }
      if (device.is_dummy) continue;
      if (device.count <= 0) {
        return std::unexpected(
            CaseError(input_case.number, "device count must be positive"));
      }
      if (!std::isfinite(device.width) || !std::isfinite(device.length) ||
          device.width <= 0 || device.length <= 0) {
        return std::unexpected(
            CaseError(input_case.number,
                      "device dimensions must be finite and positive"));
      }
      if (device.finger_count <= 0) {
        return std::unexpected(
            CaseError(input_case.number, "finger count must be positive"));
      }
    }
  }

  return {};
}

}  // namespace

std::expected<Document, std::string> Parse(std::istream& input) {
  constexpr std::size_t kMaxInputBytes = 4 * 1024 * 1024;
  std::string text;
  std::array<char, 4096> buffer{};
  while (input) {
    input.read(buffer.data(), static_cast<std::streamsize>(buffer.size()));
    const auto read = static_cast<std::size_t>(input.gcount());
    if (read > kMaxInputBytes - text.size()) {
      return std::unexpected("input exceeds size limit");
    }
    text.append(buffer.data(), read);
  }
  if (input.bad()) return std::unexpected("failed to read input");

  peg::parser parser(kGrammar);
  if (!parser) throw std::logic_error("invalid input grammar");
  ConfigureActions(parser);

  std::string error;
  parser.set_logger([&error](std::size_t line, std::size_t column,
                             const std::string& message, const std::string&) {
    error = std::format("line {}, column {}: {}", line, column, message);
  });

  Document document;
  try {
    if (!parser.parse(text, document)) {
      return std::unexpected(error.empty() ? "invalid input" : std::move(error));
    }
  } catch (const std::invalid_argument& error) {
    return std::unexpected(error.what());
  }

  if (auto valid = Validate(document); !valid) {
    return std::unexpected(std::move(valid.error()));
  }
  return document;
}

}  // namespace common_centroid_placement::input
