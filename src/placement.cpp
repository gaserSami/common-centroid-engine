#include "ccp/placement.hpp"

#include <numeric>
#include <stdexcept>
#include <utility>

namespace ccp {
namespace {

constexpr Symbol InternalDummySymbol = '{';

std::size_t totalRealDeviceCount(const PlacementCaseInput& caseInput)
{
    return std::accumulate(
        caseInput.devices.begin(),
        caseInput.devices.end(),
        std::size_t{0},
        [](const std::size_t total, const DeviceInput& device) {
            return total + device.count;
        });
}

std::size_t calculateColumnCount(
    const std::size_t rowCount,
    const std::size_t realDeviceCount)
{
    (void)rowCount;
    (void)realDeviceCount;
    throw std::logic_error("column-count calculation is not implemented");
}

PlacementRequest buildPlacementRequest(const PlacementCaseInput& caseInput)
{
    const std::size_t realDeviceCount = totalRealDeviceCount(caseInput);
    const std::size_t columnCount =
        calculateColumnCount(caseInput.rowCount, realDeviceCount);

    std::vector<DeviceCount> deviceCounts;
    deviceCounts.reserve(caseInput.devices.size() + 1);

    for (const DeviceInput& device : caseInput.devices) {
        deviceCounts.push_back({device.symbol, device.count});
    }

    deviceCounts.push_back({
        InternalDummySymbol,
        caseInput.rowCount * columnCount - realDeviceCount,
    });

    return {
        caseInput.rowCount,
        columnCount,
        std::move(deviceCounts),
    };
}

MetadataBySymbol buildMetadataBySymbol(const PlacementCaseInput& caseInput)
{
    MetadataBySymbol metadataBySymbol;
    metadataBySymbol.reserve(caseInput.devices.size() + 1);

    for (const DeviceInput& device : caseInput.devices) {
        metadataBySymbol.emplace(device.symbol, device.metadata);
    }

    metadataBySymbol.emplace(caseInput.dummy.symbol, caseInput.dummy.metadata);
    return metadataBySymbol;
}

} // namespace

PlacementGrid CommonCentroidAlgorithm::place(
    const PlacementRequest& request) const
{
    (void)request;
    throw std::logic_error("placement algorithm is not implemented");
}

PlacementCaseProcessor::PlacementCaseProcessor(
    const PlacementAlgorithm& algorithm) noexcept
    : algorithm_(algorithm)
{
}

PlacementCaseResult PlacementCaseProcessor::process(
    const PlacementCaseInput& caseInput) const
{
    const PlacementRequest request = buildPlacementRequest(caseInput);
    PlacementGrid grid = algorithm_.place(request);
    grid.replaceSymbol(InternalDummySymbol, caseInput.dummy.symbol);

    return {
        caseInput.caseNumber,
        std::move(grid),
        buildMetadataBySymbol(caseInput),
    };
}

} // namespace ccp
