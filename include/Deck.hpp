#pragma once
#include <string>
#include <unordered_map>
#include <memory>
#include <vector>
#include "Card.hpp"

class Deck {
private:
    // Maps a shared pointer of a Card to its total count in the deck (e.g., 1, 2, or 3)
    std::unordered_map<std::shared_ptr<Card>, int> cardCounts;
    std::string name;

public:
    Deck(const std::string& deckName = "New Deck") : name(deckName) {}
    ~Deck() = default;

    void addCard(std::shared_ptr<Card> card, int count = 1);
    void removeCard(std::shared_ptr<Card> card, int count = 1);
    void clear();

    std::string getName() const { return name; }
    void setName(const std::string& newName) { name = newName; }
    const std::unordered_map<std::shared_ptr<Card>, int>& getCards() const { return cardCounts; }
    
    int getCardCount(std::shared_ptr<Card> card) const;
    int getTotalSize() const;

    std::string getDeckCode() const;
};