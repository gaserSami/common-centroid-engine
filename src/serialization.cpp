#include "ccp/serialization.hpp"

#include <stdexcept>

namespace ccp {

PlacementSerializer::PlacementSerializer(const bool includeDetails) noexcept
    : includeDetails_(includeDetails)
{
}

bool PlacementSerializer::includeDetails() const noexcept
{
    return includeDetails_;
}

void CsvPlacementSerializer::beginDocument(std::ostream& output)
{
    (void)output;
}

void CsvPlacementSerializer::writeCase(
    const PlacementCaseResult& caseResult,
    std::ostream& output)
{
    (void)caseResult;
    (void)output;
    (void)includeDetails();
    throw std::logic_error("CSV case serialization is not implemented");
}

void CsvPlacementSerializer::endDocument(std::ostream& output)
{
    (void)output;
}

void XmlPlacementSerializer::beginDocument(std::ostream& output)
{
    (void)output;
}

void XmlPlacementSerializer::writeCase(
    const PlacementCaseResult& caseResult,
    std::ostream& output)
{
    (void)caseResult;
    (void)output;
    (void)includeDetails();
    throw std::logic_error("XML case serialization is not implemented");
}

void XmlPlacementSerializer::endDocument(std::ostream& output)
{
    (void)output;
}

void JsonPlacementSerializer::beginDocument(std::ostream& output)
{
    (void)output;
    firstCase_ = true;
}

void JsonPlacementSerializer::writeCase(
    const PlacementCaseResult& caseResult,
    std::ostream& output)
{
    (void)caseResult;
    (void)output;
    (void)includeDetails();
    (void)firstCase_;
    throw std::logic_error("JSON case serialization is not implemented");
}

void JsonPlacementSerializer::endDocument(std::ostream& output)
{
    (void)output;
}

std::unique_ptr<PlacementSerializer> makeSerializer(
    const OutputFormat format,
    const bool includeDetails)
{
    switch (format) {
    case OutputFormat::Csv:
        return std::make_unique<CsvPlacementSerializer>(includeDetails);
    case OutputFormat::Xml:
        return std::make_unique<XmlPlacementSerializer>(includeDetails);
    case OutputFormat::Json:
        return std::make_unique<JsonPlacementSerializer>(includeDetails);
    }

    throw std::invalid_argument("unsupported output format");
}

} // namespace ccp
