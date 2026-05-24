#pragma once
#include <memory>
#include <string>
#include "DraftManager.hpp"

enum class AppState {
    Menu,
    Drafting,
    Exit
};

class AppEngine {
private:
    AppState currentState;
    std::unique_ptr<DraftManager> draftManager;

    void handleMenu();
    void handleDrafting();
    void displayCard(const std::shared_ptr<Card>& card) const;

public:
    AppEngine();
    ~AppEngine() = default;

    void run();
};