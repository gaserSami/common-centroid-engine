#include "ccp/input_parser.hpp"

#include <stdexcept>

namespace ccp {

PlacementJob InputParser::parse(std::istream& input) const
{
    (void)input;
    throw std::logic_error("input parsing is not implemented");
}

} // namespace ccp
