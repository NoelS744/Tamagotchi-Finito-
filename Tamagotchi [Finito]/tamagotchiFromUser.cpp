//tamagotchiFromUser.cpp
#define NOMINMAX //Verhindert die Definition von min und max in windows.h
#include "tamagotchiFromUser.h"
#include "gameSettings.h"
#include "zufallsGenerator.h"
#include "user.h"
#include "inputQueue.h"

#include <iostream>
#include <thread>
#include <chrono>
#include <windows.h>
#include <algorithm> // Notwendig für std::min/std::max

using namespace std;


tamagotchiFromUser::tamagotchiFromUser() : name("N/A"), tier("Hund"), gesundheit(0), hunger(0), freude(0), müdigkeit(0), isAlive(true), level(0) {};

void tamagotchiFromUser::statsRandomizer(gameSettings& settings) {
    int minStats = 0, maxStats = 0;
    // Gesundheit und Freude starten HOCH (gut)
    switch (settings.schwierigkeit) {
    case 1:
        minStats = 60;
        maxStats = 100;
        break;
    case 2:
        minStats = 40;
        maxStats = 80;
        break;
    case 3:
        minStats = 20;
        maxStats = 60;
        break;
    }

    gesundheit = zufallsGenerator(minStats, maxStats);
    freude = zufallsGenerator(minStats, maxStats);

    // mudigkeit und Hunger starten NIEDRIG (gut)
    minStats = 0, maxStats = 0;
    switch (settings.schwierigkeit) {
    case 1:
        minStats = 0;
        maxStats = 40;
        break;
    case 2:
        minStats = 40;
        maxStats = 80;
        break;
    case 3:
        minStats = 60;
        maxStats = 90;
        break;
    }

    müdigkeit = zufallsGenerator(minStats, maxStats);
    hunger = zufallsGenerator(minStats, maxStats);

}

void tamagotchiFromUser::printStats(const user& player, const gameSettings& m_settings) {
    SetConsoleOutputCP(CP_UTF8);
    system("cls");

    cout << "--- Dein Tamagotchi ";
    if (name != "N/A") {
        cout << name << " ---\n\n";
    }
    else {
        cout << tier << " ---\n\n";
    }
    cout << "o------------------o\n";
    cout << "|   _!_ Stats _!_  |  ";
    if (m_settings.timer == true && player.timerConverted == true) {
        cout << "Timer: ";
        if (player.userInGameTimeMS < 60000) { cout << player.userInGameTimeMS / 1000 << "s | "; }
        else {
            cout << player.userInGameTimeMS / 60000 << "min | ";
        }
    }
    cout << "| Score: " << player.score << " | [P]Balance: " << player.prestigeCoins << "\n";
    cout << "|------------------|\n";
    cout << "|Gesundheit: " << gesundheit << "    |\n";
    cout << "|------------------|\n";
    cout << "|Müdigkeit: " << müdigkeit << "     |\n";
    cout << "|------------------|\n";
    cout << "|Hunger: " << hunger << "        |\n";
    cout << "|------------------|\n";
    cout << "|Freude: " << freude << "        |\n";
    cout << "o------------------o\n\n\n";


    cout << "o=================o\n";
    cout << "|[1] Heilen       |\n";
    cout << "o=================o\n";
    cout << "|[2] Schlafen     |\n";
    cout << "o=================o\n";
    cout << "|[3] Füttern      |\n";
    cout << "o=================o\n";
    cout << "|[4] Spielen      |\n";
    cout << "o=================o\n";
    cout << "|[0] Exit         |\n";
    cout << "o=================o\n\n";

    cout << "> ";
}

size_t tamagotchiFromUser::handleItemSelection(user& player, inputQueue& q, size_t maxIndex, const string& inventoryType) {
    cout << "\n[0] Abbrechen | Wähle ein Item (1-" << maxIndex << "): ";
    int input = q.pop();

    if (input == 0) return 0; // Abbrechen

    if (input > 0 && input <= (int)maxIndex) {
        return (size_t)input; // Item-Index (1-basiert)
    }
    else {
        cout << "Error: Ungültige Auswahl in " << inventoryType << ".\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(500));

        return 0;
    }
}

// === FÜTTERN ===
void tamagotchiFromUser::füttern(user& m_player, inputQueue& q) {
    m_player.isUserBusy = true;
    cout << "\n--- FÜTTERN ---\n";
    cout << "[1] Standard: Apfel (-5 Hunger)\n";
    cout << "[2] Inventar: Item benutzen\n";
    cout << "Wähle Aktion: ";

    int action = q.pop();

    if (action == 1) {
        // Standardaktion: 
        cout << "Du fütterst " << name << " mit der Hand. ";
        hunger = std::max(0, hunger - 5);
        cout << "Hunger -5.\n";
    }
    else if (action == 2) {
        // Inventar-Aktion
        m_player.displayInventoryFood();
        size_t inventorySize = m_player.inventoryForFood.size(); //good pratice und kann nie negativ sein

        if (inventorySize == 0) {
            cout << "Error: Dein Essens-Inventar ist leer.\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
            goto endFeed;
        }

        size_t selection = handleItemSelection(m_player, q, inventorySize, "Essen");

        if (selection > 0) {
            size_t itemIndex = selection - 1;
            const auto& item = m_player.inventoryForFood[itemIndex];

            // Effekt auf Tamagotchi anwenden
            hunger = std::max(0, hunger - item.wert);
            cout << "Du fütterst " << name << " mit " << item.name << ". ";
            cout << "Hunger -" << item.wert << ".\n";

            // Item entfernen (Verbrauch)
            m_player.removeItemFood(itemIndex);
        }
    }
    else {
        cout << "Ungültige Aktion.\n";
    }
endFeed:
    m_player.isUserBusy = false;
}

// === SPIELEN ===
void tamagotchiFromUser::spielen(user& m_player, inputQueue& q) {
    m_player.isUserBusy = true;

    cout << "\n--- SPIELEN ---\n";
    cout << "[1] Standard: Streicheln (+5 Freude)\n";
    cout << "[2] Inventar: Spielzeug benutzen\n";
    cout << "Wähle Aktion: ";

    int action = q.pop();

    if (action == 1) {
        // Standardaktion
        cout << "Du streichelst " << name << ". ";
        freude = std::min(100, freude + 5);
        cout << "Freude +5.\n";
    }
    else if (action == 2) {
        // Inventar-Aktion (Spielzeug)
        m_player.displayInventoryToy();
        size_t inventorySize = m_player.inventoryForToys.size();

        if (inventorySize == 0) {
            cout << "Dein Spielzeug-Inventar ist leer.\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
            goto endFeed;
        }

        size_t selection = handleItemSelection(m_player, q, inventorySize, "Spielzeug");

        if (selection > 0) {
            size_t itemIndex = selection - 1;
            const auto& item = m_player.inventoryForToys[itemIndex];

            // Effekt anwenden
            freude = std::min(100, freude + item.wert);
            cout << "Du spielst mit " << name << " mit " << item.name << ". ";
            cout << "Freude +" << item.wert << ".\n";

            // Item entfernen (Spielzeuge könnten wiederverwendbar sein, aber hier entfernt)
            m_player.removeItemToy(itemIndex);
        }
    }
    else {
        cout << "Ungültige Aktion.\n";
    }
endFeed:
    m_player.isUserBusy = false;
}

// === SCHLAFEN ===
void tamagotchiFromUser::schlafen(user& m_player, inputQueue& q) {
    m_player.isUserBusy = true;

    cout << "\n--- SCHLAFEN ---\n";
    cout << "[1] Standard: Nap (-5 mudigkeit)\n";
    cout << "[2] Inventar: Schlafgegenstände benutzen\n";
    cout << "Wähle Aktion: ";

    int action = q.pop();

    if (action == 1) {
        // Standardaktion
        cout << "Tamagotchi macht ein Nap... " << name << ". ";
        müdigkeit = std::max(0, müdigkeit - 5);
        cout << "müdigkeit -5.\n";
    }
    else if (action == 2) {
        // (Schlafgegenstände)
        m_player.displayInventoryBed();
        size_t inventorySize = m_player.inventoryForBeds.size();

        if (inventorySize == 0) {
            cout << "Dein Schlafgegenstände-Inventar ist leer.\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
            goto endFeed;
        }

        size_t selection = handleItemSelection(m_player, q, inventorySize, "Schlafgegenstände");

        if (selection > 0) {
            size_t itemIndex = selection - 1;
            const auto& item = m_player.inventoryForBeds[itemIndex];

            // Effekt anwenden
            müdigkeit = std::max(0, müdigkeit - item.wert);
            cout << "Du wendest " << item.name << " auf " << name << "an. ";
            cout << "Müdigkeit -" << item.wert << ".\n";

            // Item entfernen (Verbrauch)
            m_player.removeItemBed(itemIndex);
        }
    }
    else {
        cout << "Ungültige Aktion.\n";
    }
endFeed:
    m_player.isUserBusy = false;
}

// === HEILEN ===
void tamagotchiFromUser::heilen(user& m_player, inputQueue& q) {
    m_player.isUserBusy = true;

    cout << "\n--- HEILEN ---\n";
    cout << "[1] Standard: Trösten (+5 Gesundheit)\n";
    cout << "[2] Inventar: Medizin benutzen\n";
    cout << "Wähle Aktion: ";

    int action = q.pop();

    if (action == 1) {

        cout << "Du tröstest " << name << ". ";
        gesundheit = std::min(100, gesundheit + 5);
        cout << "Gesundheit +5.\n";
    }
    else if (action == 2) {

        m_player.displayInventoryMed();
        size_t inventorySize = m_player.inventoryForMeds.size();

        if (inventorySize == 0) {
            cout << "Dein Medizin-Inventar ist leer.\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
            goto endFeed;
        }

        size_t selection = handleItemSelection(m_player, q, inventorySize, "Medizin");

        if (selection > 0) {
            size_t itemIndex = selection - 1;
            const auto& item = m_player.inventoryForMeds[itemIndex];

            // Effekt anwenden
            gesundheit = std::min(100, gesundheit + item.wert);
            cout << "Du heilst " << name << " mit " << item.name << ". ";
            cout << "Gesundheit +" << item.wert << ".\n";

            // Item entfernen (Verbrauch)
            m_player.removeItemMed(itemIndex);
        }
    }
    else {
        cout << "Ungültige Aktion.\n";
    }
endFeed:
    m_player.isUserBusy = false;
}