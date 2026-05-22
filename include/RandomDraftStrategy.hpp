#pragma once
#include "DraftStrategy.hpp"
#include <random>

class RandomDraftStrategy : public DraftStrategy {
private:
    mutable std::mt19937 rng;

public:
    RandomDraftStrategy() : rng(std::random_device{}()) {}
    ~RandomDraftStrategy() override = default;

    std::vector<std::shared_ptr<Card>> generateChoices(
        const Repository<Card>& allCards,
        const Deck& currentDeck,
        int count
    ) override;
};