#include "ccp/placement.hpp"

#include <algorithm>
#include <stdexcept>

namespace ccp {
namespace {

std::size_t divideRoundingUp(
    const std::size_t value,
    const std::size_t divisor)
{
    return value / divisor + (value % divisor != 0);
}

std::size_t calculateColumnCount(
    const std::size_t rowCount,
    const std::size_t realDeviceCount)
{
    std::size_t columnCount =
        divideRoundingUp(realDeviceCount, rowCount);
    const bool needsExtraColumn =
        realDeviceCount % 2 != 0 && rowCount * columnCount % 2 == 0;

    if (needsExtraColumn) {
        ++columnCount;
    }

    return columnCount;
}

void prepareCase(Case& inputCase)
{
    std::size_t realDeviceCount = 0;

    for (const Device& device : inputCase.devices) {
        if (!device.isDummy) {
            realDeviceCount += device.count;
        }
    }

    std::sort(
        inputCase.devices.begin(),
        inputCase.devices.end(),
        [](const Device& left, const Device& right) {
            if (left.isDummy != right.isDummy) {
                return !left.isDummy;
            }

            return left.symbol < right.symbol;
        });

    inputCase.columnCount =
        calculateColumnCount(inputCase.rowCount, realDeviceCount);
    inputCase.devices.back().count =
        inputCase.rowCount * inputCase.columnCount - realDeviceCount;
}

}

std::vector<char> Algorithm::place(const Case& inputCase) const
{
    (void)inputCase;
    throw std::logic_error("placement algorithm is not implemented");
}

void processCase(
    Case& inputCase,
    const Algorithm& algorithm)
{
    prepareCase(inputCase);
    inputCase.cells = algorithm.place(inputCase);
}

}
