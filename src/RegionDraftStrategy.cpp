#include "RegionDraftStrategy.hpp"
#include <algorithm>

std::vector<std::shared_ptr<Card>> RegionDraftStrategy::generateChoices(
    const Repository<Card>& allCards,
    const Deck& currentDeck,
    int count
) {
    auto allAvailable = allCards.getAll();
    std::vector<std::shared_ptr<Card>> filteredPool;

    for (const auto& card : allAvailable) {
        const auto& cardRegions = card->getRegions();
        if (cardRegions.empty()) continue;

        bool fullyMatches = true;
        for (const auto& reg : cardRegions) {
            if (reg != region1 && reg != region2) {
                fullyMatches = false;
                break;
            }
        }

        if (fullyMatches) {
            filteredPool.push_back(card);
        }
    }

    std::shuffle(filteredPool.begin(), filteredPool.end(), rng);
    return filteredPool;
}