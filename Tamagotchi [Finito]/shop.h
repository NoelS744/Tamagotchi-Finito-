#pragma once
#include <vector>

#include "user.h"
// Forward Declaration
class user;
class inputQueue;
class gameSettings;

class shop {
public:
    const std::vector<int> prices = { 40, 70, 100, 170 };

    void UI(user& m_player);
    void inputHandler(user& m_player, inputQueue& q, gameSettings m_settings);
    void uiFood(), uiSleep(), uiPlay(), uiMeds();
    int processTamagotchiPurchase(user& m_user, inputQueue& q, gameSettings m_settings);

private:
    // Hilfsfunktion, um Item-Kauf abzuwickeln
    void processPurchase(user& m_player, Item item, gameSettings m_settings, inputQueue& q, int category);
};

