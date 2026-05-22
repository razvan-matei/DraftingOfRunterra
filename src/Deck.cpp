#include "Deck.hpp"
#include <algorithm>
#include <iostream>
#include <lor/LoRDeckEncoder.hpp>

void Deck::addCard(std::shared_ptr<Card> card, int count) {
    if (!card || count <= 0) return;
    
    cardCounts[card] += count;
    
    if (cardCounts[card] > 3) {
        cardCounts[card] = 3;
    }
}

void Deck::removeCard(std::shared_ptr<Card> card, int count) {
    if (!card || count <= 0) return;
    
    if (cardCounts.find(card) != cardCounts.end()) {
        cardCounts[card] -= count;
        if (cardCounts[card] <= 0) {
            cardCounts.erase(card);
        }
    }
}

int Deck::getCardCount(std::shared_ptr<Card> card) const {
    auto it = cardCounts.find(card);
    return (it != cardCounts.end()) ? it->second : 0;
}

int Deck::getTotalSize() const {
    int total = 0;
    for (const auto& [card, count] : cardCounts) {
        total += count;
    }
    return total;
}

void Deck::clear() {
    cardCounts.clear();
}

std::string Deck::getDeckCode() const {
    std::vector<LoR::CardCodeAndCount> rawCards;
    
    for (const auto& [cardPtr, count] : cardCounts) {
        LoR::CardCodeAndCount item;
        item.cardCode = cardPtr->getCardCode(); 
        item.count = count;
        rawCards.push_back(item);
    }
    
    try {
        return LoR::DeckEncoder::encode(rawCards);
    } catch (const std::exception& e) {
        std::cerr << "Deck Encoding Error: " << e.what() << "\n";
        return "";
    }
}