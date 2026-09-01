#include "ccp/model.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace ccp {

PlacementGrid::PlacementGrid(
    const std::size_t rowCount,
    const std::size_t columnCount,
    std::vector<Symbol> cells)
    : rowCount_(rowCount),
      columnCount_(columnCount),
      cells_(std::move(cells))
{
    if (cells_.size() != rowCount_ * columnCount_) {
        throw std::invalid_argument("grid dimensions do not match its cell count");
    }
}

std::size_t PlacementGrid::rowCount() const noexcept
{
    return rowCount_;
}

std::size_t PlacementGrid::columnCount() const noexcept
{
    return columnCount_;
}

Symbol PlacementGrid::at(
    const std::size_t row,
    const std::size_t column) const
{
    if (row >= rowCount_ || column >= columnCount_) {
        throw std::out_of_range("grid position is outside the grid");
    }

    return cells_[row * columnCount_ + column];
}

const std::vector<Symbol>& PlacementGrid::cells() const noexcept
{
    return cells_;
}

void PlacementGrid::replaceSymbol(const Symbol from, const Symbol to) noexcept
{
    std::replace(cells_.begin(), cells_.end(), from, to);
}

} // namespace ccp
