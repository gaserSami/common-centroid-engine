#pragma once

#include "ccp/model.hpp"

#include <memory>
#include <string>

namespace ccp {

class Serializer {
public:
    virtual ~Serializer() = default;

    virtual std::string serialize(
        const std::vector<Case>& cases,
        bool includeDetails) const = 0;
};

class CsvSerializer final : public Serializer {
public:
    std::string serialize(
        const std::vector<Case>& cases,
        bool includeDetails) const override;
};

class XmlSerializer final : public Serializer {
public:
    std::string serialize(
        const std::vector<Case>& cases,
        bool includeDetails) const override;
};

class JsonSerializer final : public Serializer {
public:
    std::string serialize(
        const std::vector<Case>& cases,
        bool includeDetails) const override;
};

std::unique_ptr<Serializer> makeSerializer(OutputFormat format);

}
