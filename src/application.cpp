#include "ccp/application.hpp"

#include "ccp/parsing.hpp"
#include "ccp/serialization.hpp"

namespace ccp {

void run(
    std::istream& input,
    std::ostream& output,
    const Algorithm& algorithm)
{
    auto [format, includeDetails, cases] = parse(input);

    for (Case& inputCase : cases) {
        processCase(inputCase, algorithm);
    }

    const auto serializer = makeSerializer(format);

    output << serializer->serialize(cases, includeDetails);
}

}
