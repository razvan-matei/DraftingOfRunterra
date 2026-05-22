#pragma once
#include <string>
#include "Card.hpp"
#include "Repository.hpp"

class DatabaseManager {
private:
    Repository<Card> cardRepository;

    DatabaseManager() = default;
    ~DatabaseManager() = default;

public:
    DatabaseManager(const DatabaseManager&) = delete;
    DatabaseManager& operator=(const DatabaseManager&) = delete;

    static DatabaseManager& getInstance() {
        static DatabaseManager instance;
        return instance;
    }

    void loadAllSets(const std::string& dataRootPath);

    const Repository<Card>& getCardRepository() const { return cardRepository; }
};