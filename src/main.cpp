#include "ccp/application.hpp"
#include "ccp/placement.hpp"

#include <exception>
#include <iostream>

int main()
{
    const ccp::InputParser parser;
    const ccp::CommonCentroidAlgorithm placementAlgorithm;
    const ccp::PlacementApplication application(parser, placementAlgorithm);

    try {
        application.run(std::cin, std::cout);
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
