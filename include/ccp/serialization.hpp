#pragma once

#include "ccp/model.hpp"

#include <memory>
#include <ostream>

namespace ccp {

class PlacementSerializer {
public:
    explicit PlacementSerializer(bool includeDetails) noexcept;
    virtual ~PlacementSerializer() = default;

    virtual void beginDocument(std::ostream& output) = 0;
    virtual void writeCase(
        const PlacementCaseResult& caseResult,
        std::ostream& output) = 0;
    virtual void endDocument(std::ostream& output) = 0;

protected:
    [[nodiscard]] bool includeDetails() const noexcept;

private:
    bool includeDetails_;
};

class CsvPlacementSerializer final : public PlacementSerializer {
public:
    using PlacementSerializer::PlacementSerializer;

    void beginDocument(std::ostream& output) override;
    void writeCase(
        const PlacementCaseResult& caseResult,
        std::ostream& output) override;
    void endDocument(std::ostream& output) override;
};

class XmlPlacementSerializer final : public PlacementSerializer {
public:
    using PlacementSerializer::PlacementSerializer;

    void beginDocument(std::ostream& output) override;
    void writeCase(
        const PlacementCaseResult& caseResult,
        std::ostream& output) override;
    void endDocument(std::ostream& output) override;
};

class JsonPlacementSerializer final : public PlacementSerializer {
public:
    using PlacementSerializer::PlacementSerializer;

    void beginDocument(std::ostream& output) override;
    void writeCase(
        const PlacementCaseResult& caseResult,
        std::ostream& output) override;
    void endDocument(std::ostream& output) override;

private:
    bool firstCase_ = true;
};

[[nodiscard]] std::unique_ptr<PlacementSerializer> makeSerializer(
    OutputFormat format,
    bool includeDetails);

} // namespace ccp
