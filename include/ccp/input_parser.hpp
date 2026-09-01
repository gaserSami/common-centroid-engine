#pragma once

#include "ccp/model.hpp"

#include <istream>

namespace ccp {

class InputParser {
public:
    [[nodiscard]] PlacementJob parse(std::istream& input) const;
};

} // namespace ccp
