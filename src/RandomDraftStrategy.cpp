#include "RandomDraftStrategy.hpp"
#include <algorithm>

std::vector<std::shared_ptr<Card>> RandomDraftStrategy::generateChoices(
    const Repository<Card>& allCards,
    const Deck& currentDeck,
    int count
) {
    std::vector<std::shared_ptr<Card>> choices;
    const auto& fullPool = allCards.getAll();

    if (fullPool.empty() || count <= 0) return choices;

    auto samplePool = fullPool;
    std::shuffle(samplePool.begin(), samplePool.end(), rng);

    int actualCount = std::min(count, static_cast<int>(samplePool.size()));
    for (int i = 0; i < actualCount; ++i) {
        choices.push_back(samplePool[i]);
    }

    return choices;
}