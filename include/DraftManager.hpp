#pragma once
#include <memory>
#include <vector>
#include <iostream>
#include "Deck.hpp"
#include "DraftStrategy.hpp"
#include "Repository.hpp"

class DraftManager {
private:
    Deck draftDeck;
    std::unique_ptr<DraftStrategy> currentStrategy;
    std::vector<std::shared_ptr<Card>> currentChoices;
    int currentRound;
    int maxRounds;
    int choicesPerRound;

public:
    DraftManager(std::unique_ptr<DraftStrategy> strategy, int totalRounds = 40, int optionsCount = 3)
        : draftDeck("Draft Session Deck"), 
          currentStrategy(std::move(strategy)), 
          currentRound(1), 
          maxRounds(totalRounds), 
          choicesPerRound(optionsCount) {}

    ~DraftManager() = default;

    void nextRound(const Repository<Card>& allCards) {
        if (currentRound > maxRounds || !currentStrategy) return;

        currentChoices.clear();
        std::vector<std::shared_ptr<Card>> candidates = 
            currentStrategy->generateChoices(allCards, draftDeck, choicesPerRound);

        for (const auto& card : candidates) {
            if (currentChoices.size() >= static_cast<size_t>(choicesPerRound)) {
                break;
            }
            if (!card->isCollectible()) {
                continue;
            }
            if (draftDeck.getCardCount(card) >= 3) {
                continue;
            }
            auto it = std::find(currentChoices.begin(), currentChoices.end(), card);
            if (it != currentChoices.end()) {
                continue; 
            }
            currentChoices.push_back(card);
        }
        if (currentChoices.empty()) {
        std::cerr << "WARNING: Strategy generated candidates, but ALL were filtered out as illegal/uncollectible!\n";
    }
    }

    bool makePick(int choiceIndex, const Repository<Card>& allCards) {
        if (choiceIndex < 0 || choiceIndex >= static_cast<int>(currentChoices.size())) {
            return false; 
        }

        draftDeck.addCard(currentChoices[choiceIndex], 1);
        currentRound++;
        currentChoices.clear();

        if (!isDraftComplete()) {
            nextRound(allCards);
        }
        return true;
    }

    bool isDraftComplete() const { return currentRound > maxRounds; }
    int getCurrentRound() const { return currentRound; }
    int getMaxRounds() const { return maxRounds; }
    const std::vector<std::shared_ptr<Card>>& getCurrentChoices() const { return currentChoices; }
    const Deck& getDraftedDeck() const { return draftDeck; }

    void setStrategy(std::unique_ptr<DraftStrategy> newStrategy) {
        currentStrategy = std::move(newStrategy);
    }
};