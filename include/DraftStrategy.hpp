#pragma once
#include <vector>
#include <memory>
#include "Card.hpp"
#include "Repository.hpp"
#include "Deck.hpp"

class DraftStrategy {
public:
    virtual ~DraftStrategy() = default;

    virtual std::vector<std::shared_ptr<Card>> generateChoices(
        const Repository<Card>& allCards,
        const Deck& currentDeck,
        int count
    ) = 0;
};