#pragma once
#include "DraftStrategy.hpp"
#include <random>

class CurveDraftStrategy : public DraftStrategy {
private:
    mutable std::mt19937 rng;

public:
    CurveDraftStrategy() : rng(std::random_device{}()) {}
    ~CurveDraftStrategy() override = default;

    std::vector<std::shared_ptr<Card>> generateChoices(
        const Repository<Card>& allCards,
        const Deck& currentDeck,
        int count
    ) override;
};