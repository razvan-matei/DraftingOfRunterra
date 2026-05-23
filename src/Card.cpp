#include "Card.hpp"
#include <iostream>
#include <algorithm>

Card::Card(const nlohmann::json& json, const std::string& setID) 
    : cardCode(json.value("cardCode", "UNKNOWN")),
      name(json.value("name", "Unknown Name")),
      type(json.value("type", "Unknown Type")),
      superType(json.value("superType", "")),
      description(json.value("descriptionRaw", "")),
      setIdentifier(setID),
      cost(json.value("cost", 0)),
      attack(json.value("attack", 0)),
      health(json.value("health", 0)),
      collectible(json.value("collectible", false)) {

    if (json.contains("subtypes") && json["subtypes"].is_array()) {
        for (const auto& st : json["subtypes"]) {
            subTypes.push_back(st.get<std::string>());
        }
    }

    if (json.contains("regions") && json["regions"].is_array()) {
        for (const auto& reg : json["regions"]) {
            regions.push_back(reg.get<std::string>());
        }
    }

    localImagePath = "data/" + setIdentifier + "-lite-en_us/en_us/img/cards/" + cardCode + ".png";

    if (json.contains("keywords") && json["keywords"].is_array()) {
        for (const auto& keyword : json["keywords"]) {
            keywords.push_back(keyword.get<std::string>());
        }
    }
}

bool Card::hasRegion(const std::string& region) const {
    return std::find(regions.begin(), regions.end(), region) != regions.end();
}

void Card::debugPrint() const {
    std::cout << "[" << cardCode << "] " << name << " | Regions: ";
    for (const auto& r : regions) {
        std::cout << r << " ";
    }
    std::cout << "| Type: " << type << " | Cost: " << cost << "\n";
}