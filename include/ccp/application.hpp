#pragma once

#include "ccp/input_parser.hpp"
#include "ccp/placement.hpp"

#include <istream>
#include <ostream>

namespace ccp {

class PlacementApplication {
public:
    PlacementApplication(
        const InputParser& parser,
        const PlacementAlgorithm& placementAlgorithm) noexcept;

    void run(std::istream& input, std::ostream& output) const;

private:
    const InputParser& parser_;
    const PlacementAlgorithm& placementAlgorithm_;
};

} // namespace ccp
