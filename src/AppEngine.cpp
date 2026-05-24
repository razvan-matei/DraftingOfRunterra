#include "AppEngine.hpp"
#include "DatabaseManager.hpp"
#include "RandomDraftStrategy.hpp"
#include "RegionDraftStrategy.hpp"
#include "CurveDraftStrategy.hpp"
#include <iostream>
#include <limits>
#include <algorithm>
#include <random>

AppEngine::AppEngine() : currentState(AppState::Menu) {
    DatabaseManager::getInstance().loadAllSets("data");
}

void AppEngine::run() {
    while (currentState != AppState::Exit) {
        switch (currentState) {
            case AppState::Menu:
                handleMenu();
                break;
            case AppState::Drafting:
                handleDrafting();
                break;
            case AppState::Exit:
                break;
        }
    }
    std::cout << "Exiting Drafting of Runeterra. Goodbye!\n";
}

void AppEngine::handleMenu() {
    std::cout << "===============================================\n";
    std::cout << "             DRAFTING OF RUNETERRA             \n";
    std::cout << "===============================================\n";
    std::cout << "1. Random Draft Mode\n";
    std::cout << "2. Region Draft Mode\n";
    std::cout << "3. Curve Draft Mode\n";
    std::cout << "4. Exit Application\n";
    std::cout << "===============================================\n";
    std::cout << "Select a draft mode: ";

    int choice = 0;
    if (!(std::cin >> choice)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "\n[Error] Invalid input format. Please enter a valid number.\n\n";
        return;
    }

    if (choice == 1) {
        auto strategy = std::make_unique<RandomDraftStrategy>();
        draftManager = std::make_unique<DraftManager>(std::move(strategy), 40, 3);
        draftManager->nextRound(DatabaseManager::getInstance().getCardRepository());
        currentState = AppState::Drafting;
    } 
    else if (choice == 2) {
        std::vector<std::string> allRegions;
        for (const auto& card : DatabaseManager::getInstance().getCardRepository().getAll()) {
            for (const auto& reg : card->getRegions()) {
                if (std::find(allRegions.begin(), allRegions.end(), reg) == allRegions.end()) {
                    allRegions.push_back(reg);
                }
            }
        }

        if (allRegions.size() < 3) {
            std::cout << "\n[Error] Database contains insufficient distinct region assets.\n\n";
            return;
        }

        std::mt19937 engine(std::random_device{}());
        
        std::shuffle(allRegions.begin(), allRegions.end(), engine);
        std::vector<std::string> options1 = { allRegions[0], allRegions[1], allRegions[2] };
        
        std::cout << "\n===============================================\n";
        std::cout << "          CHOOSE YOUR FIRST REGION             \n";
        std::cout << "===============================================\n";
        for (size_t i = 0; i < 3; ++i) {
            std::cout << (i + 1) << ". " << options1[i] << "\n";
        }
        std::cout << "-----------------------------------------------\n";
        std::cout << "Select region index (1-3): ";
        
        int regChoice1 = 0;
        if (!(std::cin >> regChoice1) || regChoice1 < 1 || regChoice1 > 3) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "\n[Error] Invalid region selection choice.\n\n";
            return;
        }
        std::string selectedRegion1 = options1[regChoice1 - 1];

        allRegions.erase(std::remove(allRegions.begin(), allRegions.end(), selectedRegion1), allRegions.end());

        std::shuffle(allRegions.begin(), allRegions.end(), engine);
        std::vector<std::string> options2 = { allRegions[0], allRegions[1], allRegions[2] };
        
        std::cout << "\n===============================================\n";
        std::cout << "          CHOOSE YOUR SECOND REGION            \n";
        std::cout << "===============================================\n";
        for (size_t i = 0; i < 3; ++i) {
            std::cout << (i + 1) << ". " << options2[i] << "\n";
        }
        std::cout << "-----------------------------------------------\n";
        std::cout << "Select region index (1-3): ";

        int regChoice2 = 0;
        if (!(std::cin >> regChoice2) || regChoice2 < 1 || regChoice2 > 3) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "\n[Error] Invalid region selection choice.\n\n";
            return;
        }
        std::string selectedRegion2 = options2[regChoice2 - 1];

        std::cout << "\n[System] Regions Locked: " << selectedRegion1 << " & " << selectedRegion2 << "!\n";

        auto strategy = std::make_unique<RegionDraftStrategy>(selectedRegion1, selectedRegion2);
        draftManager = std::make_unique<DraftManager>(std::move(strategy), 40, 3);
        draftManager->nextRound(DatabaseManager::getInstance().getCardRepository());
        currentState = AppState::Drafting;
    } 
    else if (choice == 3) {
        // Instantiate the Curve Strategy tracking cost progression phases
        auto strategy = std::make_unique<CurveDraftStrategy>();
        draftManager = std::make_unique<DraftManager>(std::move(strategy), 40, 3);
        draftManager->nextRound(DatabaseManager::getInstance().getCardRepository());
        currentState = AppState::Drafting;
    }
    else if (choice == 4) {
        currentState = AppState::Exit;
    } 
    else {
        std::cout << "\n[Error] Choice matching option index " << choice << " not found.\n\n";
    }
}

void AppEngine::handleDrafting() {
    if (!draftManager) {
        currentState = AppState::Menu;
        return;
    }

    if (draftManager->isDraftComplete()) {
        std::cout << "\n===============================================\n";
        std::cout << "               DRAFT COMPLETED!                \n";
        std::cout << "===============================================\n";
        
        const Deck& finalDeck = draftManager->getDraftedDeck();
        std::cout << "Your Final Deck Composition (" << finalDeck.getTotalSize() << " cards):\n\n";
        
        for (const auto& [card, count] : finalDeck.getCards()) {
            std::cout << "  - " << card->getName() << " x" << count << " [" << card->getCardCode() << "]\n";
        }
        
        std::cout << "\nGenerated Deck Code (Copy & Paste directly into Legends of Runeterra):\n";
        std::cout << "------------------------------------------------\n";
        std::cout << finalDeck.getDeckCode() << "\n";
        std::cout << "------------------------------------------------\n\n";
        
        std::cout << "Press Enter to clear draft session data and go back to Main Menu...";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cin.get();
        
        draftManager.reset();
        currentState = AppState::Menu;
        return;
    }

    // Dynamic helper output identifying which curve tier is rolling
    int currentSize = draftManager->getDraftedDeck().getTotalSize();
    std::string tierLabel = "Random Cost";
    if (currentSize < 10) tierLabel = "Cost Tier: 0-3 Mana";
    else if (currentSize < 20) tierLabel = "Cost Tier: 4-6 Mana";
    else if (currentSize < 30) tierLabel = "Cost Tier: 7+ Mana";

    std::cout << "\n===============================================\n";
    std::cout << " Round: [" << draftManager->getCurrentRound() << " / " << draftManager->getMaxRounds() << "] | ";
    std::cout << "Deck Size: [" << currentSize << " / 40]\n";
    std::cout << " Mode Context: [" << tierLabel << "]\n";
    std::cout << "===============================================\n";
    std::cout << "Available selections for this choice iteration:\n";

    const auto& choices = draftManager->getCurrentChoices();
    if (choices.empty()) {
        std::cout << "\n[Notice] Pool depleted for this specific filter variant!\n";
        std::cout << "Skipping step automatically...\n";
        while(!draftManager->isDraftComplete()) {
            draftManager->makePick(-1, DatabaseManager::getInstance().getCardRepository());
        }
        return;
    }

    for (size_t i = 0; i < choices.size(); ++i) {
        std::cout << "\nOption (" << (i + 1) << "): ";
        displayCard(choices[i]);
    }
    std::cout << "-----------------------------------------------\n";
    std::cout << "Enter choice item number (1-" << choices.size() << "): ";

    int selection = 0;
    if (!(std::cin >> selection)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "\n[Error] Invalid choice structure input format.\n";
        return;
    }

    int zeroIndexedSelection = selection - 1;
    if (zeroIndexedSelection >= 0 && zeroIndexedSelection < static_cast<int>(choices.size())) {
        draftManager->makePick(zeroIndexedSelection, DatabaseManager::getInstance().getCardRepository());
    } else {
        std::cout << "\n[Error] Input index out of valid range bounds (" << selection << "). Try again.\n";
    }
}

void AppEngine::displayCard(const std::shared_ptr<Card>& card) const {
    if (!card) return;
    
    std::cout << card->getName() << " \n";
    std::cout << "    Cost: " << card->getCost() << " Mana | Type: " << card->getType();
    
    if (!card->getRegions().empty()) {
        std::cout << " | Region: ";
        for (size_t i = 0; i < card->getRegions().size(); ++i) {
            std::cout << card->getRegions()[i] << (i + 1 < card->getRegions().size() ? ", " : "");
        }
    }
    
    if (card->getType() == "Unit" || card->getType() == "Champion") {
        std::cout << " | Stats: " << card->getAttack() << " ATK / " << card->getHealth() << " HP";
    }
    std::cout << "\n    Card Reference Token: " << card->getCardCode() << "\n";
}