#include "CurveDraftStrategy.hpp"
#include <algorithm>

std::vector<std::shared_ptr<Card>> CurveDraftStrategy::generateChoices(
    const Repository<Card>& allCards,
    const Deck& currentDeck,
    int count
) {
    auto allAvailable = allCards.getAll();
    std::vector<std::shared_ptr<Card>> filteredPool;
    
    int currentDeckSize = currentDeck.getTotalSize();

    for (const auto& card : allAvailable) {
        int cost = card->getCost();

        if (currentDeckSize < 10) {
            // Phase 1: First 10 cards (0-3 Cost)
            if (cost >= 0 && cost <= 3) {
                filteredPool.push_back(card);
            }
        } 
        else if (currentDeckSize < 20) {
            // Phase 2: Next 10 cards (4-6 Cost)
            if (cost >= 4 && cost <= 6) {
                filteredPool.push_back(card);
            }
        } 
        else if (currentDeckSize < 30) {
            // Phase 3: Next 10 cards (7+ Cost)
            if (cost >= 7) {
                filteredPool.push_back(card);
            }
        } 
        else {
            // Phase 4: Last 10 cards (Random/Any Cost)
            filteredPool.push_back(card);
        }
    }

    // Fallback alignment check to ensure robust execution
    if (filteredPool.empty()) {
        filteredPool = allAvailable;
    }

    std::shuffle(filteredPool.begin(), filteredPool.end(), rng);
    return filteredPool;
}