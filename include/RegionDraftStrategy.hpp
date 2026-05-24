#pragma once
#include "DraftStrategy.hpp"
#include <string>
#include <random>

class RegionDraftStrategy : public DraftStrategy {
private:
    std::string region1;
    std::string region2;
    mutable std::mt19937 rng;

public:
    RegionDraftStrategy(std::string r1, std::string r2)
        : region1(std::move(r1)), region2(std::move(r2)), rng(std::random_device{}()) {}
    ~RegionDraftStrategy() override = default;

    std::vector<std::shared_ptr<Card>> generateChoices(
        const Repository<Card>& allCards,
        const Deck& currentDeck,
        int count
    ) override;
};