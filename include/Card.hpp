#pragma once
#include <string>
#include <vector>
#include <nlohmann/json.hpp>

class Card {
private:
    std::string cardCode;
    std::string name;
    std::string type;
    std::vector<std::string> subTypes;
    std::string superType;
    std::string description;
    std::string localImagePath;
    std::string setIdentifier;
    int cost;
    int attack;
    int health;
    std::vector<std::string> regions;
    std::vector<std::string> keywords;
    bool collectible;

public:
    explicit Card(const nlohmann::json& json, const std::string& setID);
    ~Card() = default;

    const std::string& getCardCode() const { return cardCode; }
    const std::string& getName() const { return name; }
    const std::string& getType() const { return type; }
    const std::vector<std::string>& getSubTypes() const { return subTypes; }
    const std::string& getSuperType() const { return superType; }
    const std::string& getDescription() const { return description; }
    const std::string& getLocalImagePath() const { return localImagePath; }
    const std::string& getSetIdentifier() const { return setIdentifier; }
    
    int getCost() const { return cost; }
    int getAttack() const { return attack; }
    int getHealth() const { return health; }
    
    const std::vector<std::string>& getRegions() const { return regions; }
    const std::vector<std::string>& getKeywords() const { return keywords; }

    bool hasRegion(const std::string& region) const;
    bool isCollectible() const { return collectible; }
    void debugPrint() const;
};
