//user.cpp
#include "user.h"
#include "gameSettings.h"

#include <iostream>
#include <string>

using namespace std;

class gameSettings m_uGameSetings; //um die schwierigkeit zu bekommen

user::user() : score(0), inGame(false), inSettings(false), inShop(false), inHomeScreen(true), inRun(true), userInGameTimeMS(0), userLevelUpInXP(0), userInLevelTimeMS(0), userPerRunProfit(0), isUserBusy(false), timerConverted(false) {}

int user::getUserINTInput() {
    int x;

    bool userInputValid = false;

    while (userInputValid == false) {

        cin >> x;

        if (x == 1 || x == 2 || x == 3 || x == 0) {
            return x;

            userInputValid = true;
        }
        else {
            cout << "Ungueltige Eingabe. Bitte erneut versuchen: ";
        }
    }
}


int user::userLeveUpCalculation(gameSettings& m_gameSettings) {
    int basisWert;

    // VERWENDE m_gameSettings, NICHT m_uGameSetings!
    switch (m_gameSettings.schwierigkeit) {
    case 1:
        basisWert = 10000;
        return basisWert + (userInGameTimeMS / 4);
        break;

    case 2:
        basisWert = 5000;
        return basisWert + (userInGameTimeMS / 4);
        break;

    case 3:
        basisWert = 3500;
        return basisWert + (userInGameTimeMS / 4);
        break;

    default:
        cout << "Fehler beim erstellen der Werte." << endl;
        return -1;
    }
}
void user::removeItemFood(size_t index) {
    if (index < inventoryForFood.size()) {
        inventoryForFood.erase(inventoryForFood.begin() + index);
    }
}
void user::displayInventoryFood() { // <-- user u entfernt
    std::cout << "\n--- Essen Inventar ---\n";
    if (inventoryForFood.empty()) {
        std::cout << "Inventar ist leer.\n";
        return;
    }
    for (size_t i = 0; i < inventoryForFood.size(); ++i) {
        std::cout << "[" << i + 1 << "] " << inventoryForFood[i].name // <-- Index beginnt bei 1 f�r User-Input
            << " (+Hunger: " << inventoryForFood[i].wert << ")\n";
    }
}


void user::removeItemToy(size_t index) {
    if (index < inventoryForToys.size()) {
        inventoryForToys.erase(inventoryForToys.begin() + index);
    }
}
void user::displayInventoryToy() { // <-- user u entfernt
    std::cout << "\n--- Spielzeug Inventar ---\n";
    if (inventoryForToys.empty()) {
        std::cout << "Inventar ist leer.\n";
        return;
    }
    for (size_t i = 0; i < inventoryForToys.size(); ++i) {
        std::cout << "[" << i + 1 << "] " << inventoryForToys[i].name // <-- Index beginnt bei 1
            << " (+Freude: " << inventoryForToys[i].wert << ")\n";
    }
}


void user::removeItemMed(size_t index) {
    if (index < inventoryForMeds.size()) {
        inventoryForMeds.erase(inventoryForMeds.begin() + index);
    }
}
void user::displayInventoryMed() { // <-- user u entfernt
    std::cout << "\n--- Medizin Inventar ---\n";
    if (inventoryForMeds.empty()) {
        std::cout << "Inventar ist leer.\n";
        return;
    }
    for (size_t i = 0; i < inventoryForMeds.size(); ++i) {
        std::cout << "[" << i + 1 << "] " << inventoryForMeds[i].name // <-- Index beginnt bei 1
            << " (+Gesundheit: " << inventoryForMeds[i].wert << ")\n";
    }
}

void user::removeItemBed(size_t index) {
    if (index < inventoryForBeds.size()) {
        inventoryForBeds.erase(inventoryForBeds.begin() + index);
    }
}
void user::displayInventoryBed() { // <-- user u entfernt
    std::cout << "\n--- Betten Inventar ---\n";
    if (inventoryForBeds.empty()) {
        std::cout << "Inventar ist leer.\n";
        return;
    }
    for (size_t i = 0; i < inventoryForBeds.size(); ++i) {
        std::cout << "[" << i + 1 << "] " << inventoryForBeds[i].name
            << " (+Muedigkeit: " << inventoryForBeds[i].wert << ")\n";
    }
}



