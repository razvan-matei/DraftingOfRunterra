#include "RandomDraftStrategy.hpp"
#include <algorithm>

std::vector<std::shared_ptr<Card>> RandomDraftStrategy::generateChoices(
    const Repository<Card>& allCards,
    const Deck& currentDeck,
    int count
) {
    auto pool = allCards.getAll();
    std::shuffle(pool.begin(), pool.end(), rng);
    return pool;
}