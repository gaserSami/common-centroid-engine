#pragma once

#include "ccp/model.hpp"

namespace ccp {

class PlacementAlgorithm {
public:
    virtual ~PlacementAlgorithm() = default;

    [[nodiscard]] virtual PlacementGrid place(
        const PlacementRequest& request) const = 0;
};

class CommonCentroidAlgorithm final : public PlacementAlgorithm {
public:
    [[nodiscard]] PlacementGrid place(
        const PlacementRequest& request) const override;
};

class PlacementCaseProcessor {
public:
    explicit PlacementCaseProcessor(const PlacementAlgorithm& algorithm) noexcept;

    [[nodiscard]] PlacementCaseResult process(
        const PlacementCaseInput& caseInput) const;

private:
    const PlacementAlgorithm& algorithm_;
};

} // namespace ccp
