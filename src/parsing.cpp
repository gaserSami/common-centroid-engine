#include "ccp/parsing.hpp"

#include <sstream>
#include <string>

namespace ccp {
namespace {

OutputFormat readOutputFormat(std::istream& input)
{
    std::string line;
    std::getline(input, line);
    const std::string format = line.substr(line.find('=') + 1);

    if (format == "XML") {
        return OutputFormat::Xml;
    }

    if (format == "JSON") {
        return OutputFormat::Json;
    }

    return OutputFormat::Csv;
}

bool readIncludeDetails(std::istream& input)
{
    std::string line;
    std::getline(input, line);
    return line.substr(line.find('=') + 1) == "true";
}

Device parseDevice(const std::string& line, const bool isDummy)
{
    std::istringstream stream(line);
    std::string symbol;
    Device device;

    std::getline(stream, symbol, ',');
    std::getline(stream >> std::ws, device.name, ',');
    std::getline(stream >> std::ws, device.type, ',');

    device.symbol = symbol.front();
    device.isDummy = isDummy;

    if (!isDummy) {
        char comma;
        stream >> device.count >> comma
               >> device.width >> comma
               >> device.length >> comma
               >> device.fingerCount;
    }

    return device;
}

Case readCase(std::istream& input, const std::string& caseHeader)
{
    std::string line;
    Case inputCase;

    inputCase.number =
        std::stoi(caseHeader.substr(caseHeader.find('=') + 1));

    std::getline(input, line);
    inputCase.rowCount =
        std::stoull(line.substr(line.find('=') + 1));

    std::getline(input, line); // #DEVICES
    std::getline(input, line); // device header

    while (std::getline(input, line) && line != "#DUMMIES") {
        inputCase.devices.push_back(parseDevice(line, false));
    }

    std::getline(input, line); // dummy header
    std::getline(input, line); // dummy
    inputCase.devices.push_back(parseDevice(line, true));
    return inputCase;
}

std::vector<Case> readCases(std::istream& input)
{
    std::vector<Case> cases;

    for (std::string line; std::getline(input, line);) {
        if (!line.empty()) {
            cases.push_back(readCase(input, line));
        }
    }

    return cases;
}

}

std::tuple<OutputFormat, bool, std::vector<Case>> parse(std::istream& input)
{
    const OutputFormat outputFormat = readOutputFormat(input);
    const bool includeDetails = readIncludeDetails(input);

    return {outputFormat, includeDetails, readCases(input)};
}

}
