#include "DatabaseManager.hpp"
#include <fstream>
#include <iostream>
#include <filesystem>

namespace fs = std::filesystem;

void DatabaseManager::loadAllSets(const std::string& dataRootPath) {
    if (!fs::exists(dataRootPath) || !fs::is_directory(dataRootPath)) {
        std::cerr << "Database Error: Directory root path not found: " << dataRootPath << "\n";
        return;
    }

    for (const auto& entry : fs::directory_iterator(dataRootPath)) {
        if (entry.is_directory()) {
            std::string folderName = entry.path().filename().string();
            
            size_t suffixPos = folderName.find("-lite-en_us");
            if (suffixPos != std::string::npos) {
                std::string setID = folderName.substr(0, suffixPos);
                
                std::string jsonPath = entry.path().string() + "/en_us/data/" + setID + "-en_us.json";

                if (fs::exists(jsonPath)) {
                    std::ifstream file(jsonPath);
                    if (!file.is_open()) {
                        std::cerr << "Warning: Unable to open file: " << jsonPath << "\n";
                        continue;
                    }

                    nlohmann::json cardArray;
                    try {
                        file >> cardArray;
                        
                        if (cardArray.is_array()) {
                            for (const auto& cardJson : cardArray) {
                                auto newCard = std::make_shared<Card>(cardJson, setID);
                                cardRepository.add(newCard);
                            }
                            std::cout << "Loaded subset package [" << setID << "] successfully.\n";
                        }
                    } catch (const std::exception& e) {
                        std::cerr << "Failed to parse file: " << jsonPath << " -> " << e.what() << "\n";
                    }
                }
            }
        }
    }
    std::cout << "\n--- System Database Ready. Assets Index initialized with " 
              << cardRepository.size() << " total cards. ---\n\n";
}