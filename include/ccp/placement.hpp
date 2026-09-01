#pragma once

#include "ccp/model.hpp"

namespace ccp {

class Algorithm {
public:
    virtual ~Algorithm() = default;

    virtual std::vector<char> place(
        const Case& inputCase) const;
};

void processCase(
    Case& inputCase,
    const Algorithm& algorithm);

}
