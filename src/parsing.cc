#include "common_centroid_placement/parsing.h"

#include <array>
#include <charconv>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <istream>
#include <optional>
#include <string>
#include <string_view>
#include <system_error>
#include <unordered_set>
#include <utility>
#include <vector>

#include "absl/status/status.h"
#include "absl/status/statusor.h"
#include "common_centroid_placement/model.h"

namespace common_centroid_placement {
namespace {

enum class Section {
  kNone,
  kDevices,
  kDummies,
};

std::string_view Trim(std::string_view text) {
  constexpr std::string_view kWhitespace = " \t\r\n";
  const std::size_t first = text.find_first_not_of(kWhitespace);
  if (first == std::string_view::npos) {
    return {};
  }
  return text.substr(first, text.find_last_not_of(kWhitespace) - first + 1);
}

absl::Status InputError(std::size_t line_number, std::string message) {
  return absl::InvalidArgumentError("line " + std::to_string(line_number) +
                                    ": " + std::move(message));
}

template <typename Number>
absl::StatusOr<Number> ParseNumber(std::string_view text,
                                   std::size_t line_number,
                                   std::string_view field_name) {
  text = Trim(text);
  Number value{};
  const auto [end, error] =
      std::from_chars(text.data(), text.data() + text.size(), value);

  if (text.empty() || error == std::errc::invalid_argument ||
      end != text.data() + text.size()) {
    return InputError(line_number,
                      std::string(field_name) + " must be a number");
  }
  if (error == std::errc::result_out_of_range) {
    return InputError(line_number,
                      std::string(field_name) + " is out of range");
  }
  return value;
}

std::vector<std::string_view> SplitFields(std::string_view line) {
  std::vector<std::string_view> fields;

  while (true) {
    const std::size_t comma = line.find(',');
    fields.push_back(Trim(line.substr(0, comma)));
    if (comma == std::string_view::npos) {
      return fields;
    }
    line.remove_prefix(comma + 1);
  }
}

absl::StatusOr<Symbol> ParseSymbol(std::string_view text,
                                   std::size_t line_number,
                                   bool is_dummy) {
  if (text.size() != 1) {
    return InputError(line_number, "symbol must contain exactly one character");
  }

  const Symbol symbol = text.front();
  if (!std::isgraph(static_cast<unsigned char>(symbol))) {
    return InputError(line_number, "symbol must be visible");
  }
  if (is_dummy && symbol != '*') {
    return InputError(line_number, "dummy symbol must be '*'");
  }
  if (!is_dummy && symbol == '*') {
    return InputError(line_number, "'*' is reserved for the dummy device");
  }
  if (symbol == '#' || symbol == ',') {
    return InputError(line_number, "symbol conflicts with the input format");
  }
  return symbol;
}

absl::StatusOr<Device> ParseDevice(std::string_view line,
                                   std::size_t line_number, bool is_dummy) {
  const std::vector<std::string_view> fields = SplitFields(line);
  const std::size_t expected_field_count = is_dummy ? 3 : 7;
  if (fields.size() != expected_field_count) {
    return InputError(
        line_number,
        "expected " + std::to_string(expected_field_count) + " fields");
  }

  absl::StatusOr<Symbol> symbol =
      ParseSymbol(fields[0], line_number, is_dummy);
  if (!symbol.ok()) {
    return symbol.status();
  }
  if (fields[1].empty() || fields[2].empty()) {
    return InputError(line_number, "device name and type must not be empty");
  }

  Device device;
  device.symbol = *symbol;
  device.name = fields[1];
  device.type = fields[2];
  device.is_dummy = is_dummy;

  if (is_dummy) {
    return device;
  }

  absl::StatusOr<std::size_t> count =
      ParseNumber<std::size_t>(fields[3], line_number, "device count");
  absl::StatusOr<double> width =
      ParseNumber<double>(fields[4], line_number, "device width");
  absl::StatusOr<double> length =
      ParseNumber<double>(fields[5], line_number, "device length");
  absl::StatusOr<int> finger_count =
      ParseNumber<int>(fields[6], line_number, "finger count");

  if (!count.ok()) {
    return count.status();
  }
  if (!width.ok()) {
    return width.status();
  }
  if (!length.ok()) {
    return length.status();
  }
  if (!finger_count.ok()) {
    return finger_count.status();
  }
  if (*count == 0) {
    return InputError(line_number, "device count must be positive");
  }
  if (!std::isfinite(*width) || *width <= 0 || !std::isfinite(*length) ||
      *length <= 0) {
    return InputError(line_number, "device dimensions must be positive");
  }
  if (*finger_count <= 0) {
    return InputError(line_number, "finger count must be positive");
  }

  device.count = *count;
  device.width = *width;
  device.length = *length;
  device.finger_count = *finger_count;
  return device;
}

absl::StatusOr<std::string_view> DirectiveValue(
    std::string_view line, std::string_view directive,
    std::size_t line_number) {
  if (!line.starts_with(directive)) {
    return InputError(line_number,
                      std::string(directive.substr(0, directive.size() - 1)) +
                          " is malformed");
  }

  const std::string_view value = Trim(line.substr(directive.size()));
  if (value.empty()) {
    return InputError(line_number, "directive value must not be empty");
  }
  return value;
}

}  // namespace

absl::StatusOr<ParsedInput> Parse(std::istream& input) {
  std::optional<OutputFormat> output_format;
  std::optional<bool> include_details;
  std::vector<Case> cases;
  std::unordered_set<int> case_numbers;

  bool has_case = false;
  int case_number = 0;
  std::optional<std::size_t> row_count;
  std::vector<Device> devices;
  std::array<bool, 256> seen_symbols{};
  Section section = Section::kNone;
  std::size_t dummy_count = 0;

  const auto finish_case = [&](std::size_t line_number) -> absl::Status {
    if (!has_case) {
      return absl::OkStatus();
    }
    if (!row_count.has_value()) {
      return InputError(line_number, "case is missing #ROWS");
    }
    if (section != Section::kDummies || dummy_count != 1) {
      return InputError(line_number,
                        "case must contain exactly one dummy device");
    }
    if (devices.size() == 1) {
      return InputError(line_number, "case must contain a real device");
    }

    cases.emplace_back(case_number, *row_count, std::move(devices));
    devices.clear();
    seen_symbols.fill(false);
    row_count.reset();
    section = Section::kNone;
    dummy_count = 0;
    return absl::OkStatus();
  };

  std::string storage;
  std::size_t line_number = 0;
  while (std::getline(input, storage)) {
    ++line_number;
    const std::string_view line = Trim(storage);
    if (line.empty()) {
      continue;
    }

    if (line.starts_with("#OUTPUT_FORMAT")) {
      if (has_case || output_format.has_value()) {
        return InputError(line_number,
                          "#OUTPUT_FORMAT must appear once before all cases");
      }
      absl::StatusOr<std::string_view> value =
          DirectiveValue(line, "#OUTPUT_FORMAT=", line_number);
      if (!value.ok()) {
        return value.status();
      }
      if (*value == "CSV") {
        output_format = OutputFormat::kCsv;
      } else if (*value == "XML") {
        output_format = OutputFormat::kXml;
      } else if (*value == "JSON") {
        output_format = OutputFormat::kJson;
      } else {
        return InputError(line_number,
                          "output format must be CSV, XML, or JSON");
      }
      continue;
    }

    if (line.starts_with("#INCLUDE_DETAILS")) {
      if (has_case || include_details.has_value()) {
        return InputError(
            line_number,
            "#INCLUDE_DETAILS must appear once before all cases");
      }
      absl::StatusOr<std::string_view> value =
          DirectiveValue(line, "#INCLUDE_DETAILS=", line_number);
      if (!value.ok()) {
        return value.status();
      }
      if (*value == "true") {
        include_details = true;
      } else if (*value == "false") {
        include_details = false;
      } else {
        return InputError(line_number,
                          "#INCLUDE_DETAILS must be true or false");
      }
      continue;
    }

    if (line.starts_with("#CASE")) {
      if (!output_format.has_value() || !include_details.has_value()) {
        return InputError(line_number,
                          "output settings must appear before the first case");
      }
      const absl::Status status = finish_case(line_number);
      if (!status.ok()) {
        return status;
      }

      absl::StatusOr<std::string_view> value =
          DirectiveValue(line, "#CASE=", line_number);
      if (!value.ok()) {
        return value.status();
      }
      absl::StatusOr<int> parsed_case_number =
          ParseNumber<int>(*value, line_number, "case number");
      if (!parsed_case_number.ok()) {
        return parsed_case_number.status();
      }
      if (*parsed_case_number <= 0) {
        return InputError(line_number, "case number must be positive");
      }
      if (!case_numbers.insert(*parsed_case_number).second) {
        return InputError(line_number, "case number must be unique");
      }

      has_case = true;
      case_number = *parsed_case_number;
      continue;
    }

    if (line.starts_with("#ROWS")) {
      if (!has_case || row_count.has_value() || section != Section::kNone) {
        return InputError(line_number, "#ROWS is out of order");
      }
      absl::StatusOr<std::string_view> value =
          DirectiveValue(line, "#ROWS=", line_number);
      if (!value.ok()) {
        return value.status();
      }
      absl::StatusOr<std::size_t> parsed_row_count =
          ParseNumber<std::size_t>(*value, line_number, "row count");
      if (!parsed_row_count.ok()) {
        return parsed_row_count.status();
      }
      if (*parsed_row_count == 0) {
        return InputError(line_number, "row count must be positive");
      }
      row_count = *parsed_row_count;
      continue;
    }

    if (line == "#DEVICES") {
      if (!has_case || !row_count.has_value() || section != Section::kNone) {
        return InputError(line_number, "#DEVICES is out of order");
      }
      section = Section::kDevices;
      continue;
    }

    if (line == "#DUMMIES") {
      if (section != Section::kDevices || devices.empty()) {
        return InputError(line_number, "#DUMMIES is out of order");
      }
      section = Section::kDummies;
      continue;
    }

    if (line.front() == '#') {
      if (line.find('=') != std::string_view::npos) {
        return InputError(line_number, "unknown directive");
      }
      continue;
    }

    if (section == Section::kNone) {
      return InputError(line_number, "data row is outside a section");
    }

    const bool is_dummy = section == Section::kDummies;
    if (is_dummy && dummy_count == 1) {
      return InputError(line_number, "case has more than one dummy device");
    }
    absl::StatusOr<Device> device =
        ParseDevice(line, line_number, is_dummy);
    if (!device.ok()) {
      return device.status();
    }

    const unsigned char symbol_index =
        static_cast<unsigned char>(device->symbol);
    if (seen_symbols[symbol_index]) {
      return InputError(line_number, "device symbol must be unique");
    }
    seen_symbols[symbol_index] = true;
    devices.push_back(std::move(*device));
    dummy_count += is_dummy;
  }

  if (input.bad()) {
    return absl::InternalError("failed to read input");
  }
  const absl::Status status = finish_case(line_number + 1);
  if (!status.ok()) {
    return status;
  }
  if (!output_format.has_value() || !include_details.has_value()) {
    return absl::InvalidArgumentError("input is missing output settings");
  }
  if (cases.empty()) {
    return absl::InvalidArgumentError("input does not contain a case");
  }

  return ParsedInput{*output_format, *include_details, std::move(cases)};
}

}  // namespace common_centroid_placement
