#pragma once

#include <cstddef>
#include <string>
#include <unordered_map>
#include <variant>
#include <vector>

namespace ccp {

using Symbol = char;

// Parsed input

struct DeviceMetadata {
    std::string name;
    std::string deviceType;
    double width;
    double length;
    int fingerCount;
};

struct DummyMetadata {
    std::string name;
    std::string dummyType;
};

struct DeviceInput {
    Symbol symbol;
    std::size_t count;
    DeviceMetadata metadata;
};

struct DummyDeviceInput {
    Symbol symbol;
    DummyMetadata metadata;
};

// One case exactly as needed after parsing and before placement.
struct PlacementCaseInput {
    int caseNumber;
    std::size_t rowCount;
    std::vector<DeviceInput> devices;
    DummyDeviceInput dummy;
};

enum class OutputFormat {
    Csv,
    Xml,
    Json,
};

struct OutputSettings {
    OutputFormat format;
    bool includeDetails;
};

struct PlacementJob {
    OutputSettings outputSettings;
    std::vector<PlacementCaseInput> cases;
};

// Normalized placement data

struct DeviceCount {
    Symbol symbol;
    std::size_t count;
};

// Format-neutral input shared by every placement algorithm.
struct PlacementRequest {
    std::size_t rowCount;
    std::size_t columnCount;
    std::vector<DeviceCount> deviceCounts;
};

class PlacementGrid {
public:
    PlacementGrid(
        std::size_t rowCount,
        std::size_t columnCount,
        std::vector<Symbol> cells);

    [[nodiscard]] std::size_t rowCount() const noexcept;
    [[nodiscard]] std::size_t columnCount() const noexcept;
    [[nodiscard]] Symbol at(std::size_t row, std::size_t column) const;
    [[nodiscard]] const std::vector<Symbol>& cells() const noexcept;

    void replaceSymbol(Symbol from, Symbol to) noexcept;

private:
    std::size_t rowCount_;
    std::size_t columnCount_;
    std::vector<Symbol> cells_;
};

// Serializer input

using CellMetadata = std::variant<DeviceMetadata, DummyMetadata>;
using MetadataBySymbol = std::unordered_map<Symbol, CellMetadata>;

// A completed case containing everything a serializer may need.
struct PlacementCaseResult {
    int caseNumber;
    PlacementGrid grid;
    MetadataBySymbol metadataBySymbol;
};

} // namespace ccp
