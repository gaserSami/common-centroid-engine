#pragma once

#include "ccp/model.hpp"

#include <istream>
#include <tuple>

namespace ccp {

std::tuple<OutputFormat, bool, std::vector<Case>> parse(std::istream& input);

}
