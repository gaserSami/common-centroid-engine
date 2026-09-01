#include "ccp/serialization.hpp"

#include <stdexcept>

namespace ccp {

std::string CsvSerializer::serialize(
    const std::vector<Case>& cases,
    const bool includeDetails) const
{
    (void)cases;
    (void)includeDetails;
    throw std::logic_error("CSV serialization is not implemented");
}

std::string XmlSerializer::serialize(
    const std::vector<Case>& cases,
    const bool includeDetails) const
{
    (void)cases;
    (void)includeDetails;
    throw std::logic_error("XML serialization is not implemented");
}

std::string JsonSerializer::serialize(
    const std::vector<Case>& cases,
    const bool includeDetails) const
{
    (void)cases;
    (void)includeDetails;
    throw std::logic_error("JSON serialization is not implemented");
}

std::unique_ptr<Serializer> makeSerializer(const OutputFormat format)
{
    switch (format) {
    case OutputFormat::Csv:
        return std::make_unique<CsvSerializer>();
    case OutputFormat::Xml:
        return std::make_unique<XmlSerializer>();
    case OutputFormat::Json:
        return std::make_unique<JsonSerializer>();
    }

    throw std::invalid_argument("unsupported output format");
}

}
