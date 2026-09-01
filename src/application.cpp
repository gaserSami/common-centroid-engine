#include "ccp/application.hpp"

#include "ccp/serialization.hpp"

namespace ccp {

PlacementApplication::PlacementApplication(
    const InputParser& parser,
    const PlacementAlgorithm& placementAlgorithm) noexcept
    : parser_(parser), placementAlgorithm_(placementAlgorithm)
{
}

void PlacementApplication::run(
    std::istream& input,
    std::ostream& output) const
{
    const PlacementJob job = parser_.parse(input);
    PlacementCaseProcessor caseProcessor(placementAlgorithm_);
    std::unique_ptr<PlacementSerializer> serializer = makeSerializer(
        job.outputSettings.format,
        job.outputSettings.includeDetails);

    serializer->beginDocument(output);

    for (const PlacementCaseInput& caseInput : job.cases) {
        const PlacementCaseResult caseResult = caseProcessor.process(caseInput);
        serializer->writeCase(caseResult, output);
    }

    serializer->endDocument(output);
}

} // namespace ccp
