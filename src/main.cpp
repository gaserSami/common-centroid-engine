#include "ccp/application.hpp"

#include <iostream>

int main()
{
    ccp::Algorithm algorithm;
    ccp::run(std::cin, std::cout, algorithm);
    return 0;
}
