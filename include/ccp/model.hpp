#pragma once

#include <cstddef>
#include <string>
#include <vector>

namespace ccp {

struct Device {
    char symbol;
    std::size_t count = 0;
    std::string name;
    std::string type;
    double width = 0;
    double length = 0;
    int fingerCount = 0;
    bool isDummy = false;
};

struct Case {
    // input
    int number;
    std::size_t rowCount;
    std::vector<Device> devices;

    // result
    std::size_t columnCount = 0;
    std::vector<char> cells;
};

enum class OutputFormat {
    Csv,
    Xml,
    Json,
};

}
