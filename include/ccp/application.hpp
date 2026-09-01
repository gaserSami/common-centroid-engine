#pragma once

#include "ccp/placement.hpp"

#include <istream>
#include <ostream>

namespace ccp {

// Coordinates parsing, placement, and document serialization.
void run(
    std::istream& input,
    std::ostream& output,
    const Algorithm& algorithm);

}
