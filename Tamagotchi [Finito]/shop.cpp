#include "shop.h"
#include "user.h"
#include "inputQueue.h"
#include "gameSettings.h"
#include "zufallsGenerator.h"

#include <iostream>
#include <map> //  Item-Datenbank
#include <tuple> // F�r Item-Daten
#include <vector>

using namespace std;


void shop::UI(user& m_player) {
    system("cls");

    cout << "o===============================================o\n";
    cout << "|      ||  (oUo)  _!_ Shop _!_  (oUo)  ||       |\n";
    cout << "o===============================================o\n";
    cout << "|      ||    [1] Heilgegenstände       ||       |\n";
    cout << "o-----------------------------------------------o\n";
    cout << "|      ||    [2] Schlafgegenstände     ||       |\n";
    cout << "o-----------------------------------------------o\n";
    cout << "|      ||    [3] Essensgegenstände     ||       |\n";
    cout << "o-----------------------------------------------o\n";
    cout << "|      ||    [4] Spielsachen           ||       |\n";
    cout << "o===============================================o\n";
    cout << "|      ||    [5] Tamagotchi            ||       |\n";
    cout << "o===============================================o\n";
}


tamagotchiEntity createTamagotchi(int tamagotchiCrate, int odds) {
    if (tamagotchiCrate == 1) {
        if (100 >= odds < 60) {
            return { "[Uncommon] Schlange", 120, 10, 1.2 };
            //40/100 common
        }
        if (60 < odds > 30) {
            return { "[Rare] Koala", 120, 10, 1.2 };
            // 30/100
        }
        if (30 < odds > 10) {
            return { "[Epic] Drache", 120, 10, 1.2 };
            //20/1000
        }
        if (odds <= 10) {
            return { "[Legendary] Monke", 120, 10, 1.2 };
            //10/100 rare
        }
    }
}

void tamagotchiUI() {
    system("cls");
    cout << "o======================================================o\n";
    cout << "|      ||  (oUo)  _!_ Tamagotchi _!_  (oUo)    ||      |\n";
    cout << "o======================================================o\n";
    cout << "|      ||   [1] Common Kiste - |     100 [P]   ||      |\n";
    cout << "o======================================================o\n";
    cout << "|      ||   [2] Uncommon Kiste |     200 [P]   ||      |\n";
    cout << "o======================================================o\n";
    cout << "|      ||   [3] Epic Kiste     |     500 [P]   ||      |\n";
    cout << "o======================================================o\n";
    cout << "|      ||   [4] Legendary Kiste|    1000 [P]   ||      |\n";
    cout << "o======================================================o\n";
    cout << "|      ||   [0] Zurück         |               ||      |\n";
    cout << "o======================================================o\n";

}
int shop::processTamagotchiPurchase(user& m_user, inputQueue& q, gameSettings m_settings) {
    std::vector <int> tamagotchiPrices = { 100, 200, 500, 1000 };

    tamagotchiEntity tamagotchi;
    int odds;
    while (true) {
        tamagotchiUI();

        int input = q.pop();
        // 2. Tamagotchi erstellen
        if (m_user.prestigeCoins >= tamagotchiPrices[input - 1] || m_settings.infiniteMoney == true) {
            switch (input) {

            case 1:
                m_user.prestigeCoins -= tamagotchiPrices[input - 1];
                tamagotchi = createTamagotchi(input, odds = zufallsGenerator(0, 100));
                break;
            case 2:
                m_user.prestigeCoins -= tamagotchiPrices[input - 1];
                tamagotchi = createTamagotchi(input, odds = zufallsGenerator(0, 80));
                break;
            case 3:
                m_user.prestigeCoins -= tamagotchiPrices[input - 1];
                tamagotchi = createTamagotchi(input, odds = zufallsGenerator(0, 60));
                break;
            case 4:
                m_user.prestigeCoins -= tamagotchiPrices[input - 1];
                tamagotchi = createTamagotchi(input, odds = zufallsGenerator(0, 40));
                break;
            case 0:
                return false; // Abbrechen
            }
            m_user.inventoryForTamagotchi.insert(m_user.inventoryForTamagotchi.end(), tamagotchi);
            cout << "Du hast" << tamagotchi.name << " erhalten!" << endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
        }
        cout << "Error: Zu wenig Geld!";
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }


    return true; // Erfolgreicher Kauf
}


Item createItem(int category, int index, shop m_shop) { //In shop.h definiert
    //                   <ind1,ind2>       <Name, Preis, StatWert>

    const map<pair<int, int>, tuple<string, int, int>> itemData = {
        // [1] Heilgegenstände (Gesundheit)
        {{1, 1}, {"Pflaster", m_shop.prices[0], 10}},
        {{1, 2}, {"Bandage", m_shop.prices[1], 20}},
        {{1, 3}, {"Medkit", m_shop.prices[2], 30}},
        {{1, 4}, {"Iboprofen", m_shop.prices[3], 50}},

        // [2] Schlafgegenstände (M�digkeit)
        {{2, 1}, {"Nachtlampe", m_shop.prices[0], -10}},
        {{2, 2}, {"Schlafmusik", m_shop.prices[1], -20}},
        {{2, 3}, {"Energydrink", m_shop.prices[2], -30}},
        {{2, 4}, {"DextroEnergy", m_shop.prices[3], -50}},

        // [3] Essensgegenst�nde (Hunger)
        {{3, 1}, {"Karotte", m_shop.prices[0], -10}},
        {{3, 2}, {"Worst", m_shop.prices[1], -20}},
        {{3, 3}, {"Sandwich", m_shop.prices[2], -30}},
        {{3, 4}, {"Pizza", m_shop.prices[3], -50}},

        // [4] Spielsachen (Freude)
        {{4, 1}, {"Teddy", m_shop.prices[0], 10}},
        {{4, 2}, {"Spielzeug", m_shop.prices[1], 20}},
        {{4, 3}, {"Lego", m_shop.prices[2], 30}},
        {{4, 4}, {"Videogame", m_shop.prices[3], 50}},
    };

    auto it = itemData.find({ category, index }); //sucht nach kategorie und index
    if (it != itemData.end()) { //durchsucht ob it in der Map ist
        const auto& data = it->second; // "->" nimmt alles von Map
        return { get<0>(data), get<2>(data) }; // get <0> = Name, get <2> = Wert
    }
    return { "Unbekannt", 0 }; // Standardwert f�r Fehler
}

void shop::processPurchase(user& m_player, Item item, gameSettings m_settings, inputQueue& q, int category) {
    // Preis aus der Item-Datenbank abrufen
    // Da Item {Name, Wert} nur den Wert hat, brauchen wir den Preis
    int price = 0;
    // Wir m�ssen den Preis manuell aus der UI-Logik oder der Item-Datenbank holen.
    // Da wir hier keine einfache M�glichkeit haben, nehmen wir die Preise aus der Tabelle oben:
    if (item.name == "Pflaster") price = prices[0];
    else if (item.name == "Bandage") price = prices[1];
    else if (item.name == "Medkit") price = prices[3];
    else if (item.name == "Iboprofen") price = prices[3];
    else if (item.name == "Nachtlampe") price = prices[0];
    else if (item.name == "Schlafmusik") price = prices[1];
    else if (item.name == "Energydrink") price = prices[2];
    else if (item.name == "DextroEnergy") price = prices[3];
    else if (item.name == "Karotte") price = prices[0];
    else if (item.name == "Worst") price = prices[1];
    else if (item.name == "Sandwich") price = prices[2];
    else if (item.name == "Pizza") price = prices[3];
    else if (item.name == "Teddy") price = prices[0];
    else if (item.name == "Spielzeug") price = prices[1];
    else if (item.name == "Lego") price = prices[2];
    else if (item.name == "Videogame") price = prices[3];
    else {
        cout << "Fehler: Unbekannter Item-Preis.\n";
        return;
    }


    if (m_player.prestigeCoins >= price || m_settings.infiniteMoney == true) {
        if (m_settings.infiniteMoney == false) {
            m_player.prestigeCoins -= price;
        }

        // Item zum korrekten Inventar hinzuf�gen
        switch (category) {
        case 1: // Heilgegenst�nde
            m_player.inventoryForMeds.push_back(item);
            break;
        case 2: // Schlafgegenst�nde (Betten/Usable Items)
            m_player.inventoryForBeds.push_back(item);
            break;
        case 3: // Essensgegenst�nde
            m_player.inventoryForFood.push_back(item);
            break;
        case 4: // Spielsachen
            m_player.inventoryForToys.push_back(item);
            break;
        }

        cout << "\nKauf erfolgreich: " << item.name << " für " << price << " Coins.\n";
        cout << "   Neues Guthaben: " << m_player.prestigeCoins << " Coins.\n";
    }
    else {
        cout << "\n? Nicht genug Coins! Benötigt: " << price << ", Verfögbar: " << m_player.prestigeCoins << ".\n";
    }
    // Kurze Pause, damit der Spieler die Meldung sieht
    std::this_thread::sleep_for(std::chrono::milliseconds(1500));
}


// =========================================================================
// Haupt-Input-Handler des Shops
// =========================================================================

void shop::inputHandler(user& m_player, inputQueue& q, gameSettings m_settings) {
    int mainChoice = -1;
    int itemChoice = -1;

    cout << "\n> Wähle eine Kategorie [1-5] oder [0] Zurück: ";
    mainChoice = q.pop();

    if (mainChoice == 0) {
        m_player.inShop = false;
        m_player.inHomeScreen = true;
        return;
    }

    if (mainChoice >= 1 && mainChoice <= 5) {
        switch (mainChoice) {
        case 1: shop::uiMeds(); break;
        case 2: shop::uiSleep(); break;
        case 3: shop::uiFood(); break;
        case 4: shop::uiPlay(); break;
        case 5: shop::processTamagotchiPurchase(m_player, q, m_settings); break;
        }
        cout << "\n> W�hle Item-Nummer [1-4] oder [0] Zurück: ";
        itemChoice = q.pop();

        if (itemChoice >= 1 && itemChoice <= 4) {
            Item itemToBuy = createItem(mainChoice, itemChoice, *this);

            if (itemToBuy.name != "Unbekannt") {
                processPurchase(m_player, itemToBuy, m_settings, q, mainChoice);
            }
            else {
                cout << "? Fehler: Ungültige Item-Auswahl.\n";
                std::this_thread::sleep_for(std::chrono::milliseconds(500));
            }
        }
        else if (itemChoice != 0) {
            cout << "? Ungültige Item-Nummer.\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
        }
    }
    else {
        cout << "? Ungültige Kategorie-Auswahl.\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }

    // Kurze Pause, um zu verhindern, dass die UI sofort neu gezeichnet wird, 
    // bevor der User die Fehlermeldung/Best�tigung sieht.
}

void shop::uiMeds() {
    system("cls");
    cout << "o===============================================o\n";
    cout << "|              [1] Heilgegenstände             |\n";
    cout << "o===============================================o\n";
    cout << "|   [1] Pflaster +10[G] || [2] Bandage +20[G]   |\n";
    cout << "|        [P]: 40        ||        [P]: 70       |\n";
    cout << "|-----------------------||----------------------|\n";
    cout << "|   [3] Medkit	+30[G]   || [4] Iboprofen: +50[G]|\n";
    cout << "|        [P]: 100       ||          [P]: 170    |\n";
    cout << "o===============================================|\n\n";
    cout << "o===============================================o\n";
    cout << "||  [G]Gesundheit   [M]Müdigkeit   [H]Hunger    |\n";
    cout << "|-----------------------||----------------------|\n";
    cout << "||       [F]Freude           [P]PrestigeCoins   |\n";
    cout << "o===============================================o\n";
}
void shop::uiSleep() {
    system("cls");
    cout << "o================================================o\n";
    cout << "|            [2] Schlafgegenstände               |\n";
    cout << "o================================================o\n";
    cout << "| [1] Nachtlampe -10[M] ||[2] Schlafmusik -20[M] |\n";
    cout << "|        [P]: 40        ||        [P]: 70        |\n";
    cout << "|-----------------------||-----------------------|\n";
    cout << "|[3] Energydrink -30[M] ||[4] DextroEnergy -50[M]|\n";
    cout << "|        [P]: 100       ||          [P]: 170     |\n";
    cout << "o================================================o\n\n";
    cout << "o================================================o\n";
    cout << "||  [G]Gesundheit   [M]Müdigkeit   [H]Hunger    ||\n";
    cout << "|-----------------------||-----------------------|\n";
    cout << "||       [F]Freude           [P]PrestigeCoins   ||\n";
    cout << "o================================================o\n";
}

void shop::uiFood() {
    system("cls");
    cout << "o===============================================o\n";
    cout << "|              [3] Essensgegenstände            |\n";
    cout << "o===============================================o\n";
    cout << "|    [1] Karrote -10[H]  ||   [2] Worst -20[H]  |\n";
    cout << "|        [P]: 40         ||        [P]: 70		 |\n";
    cout << "o------------------------||---------------------o\n";
    cout << "|    [3] Sandwich -30[H] ||   [4] Pizza -50[H]	 |\n";
    cout << "|        [P]: 100        ||        [P]: 170     |\n";
    cout << "o===============================================o\n";
    cout << "o===============================================o\n\n";
    cout << "||  [G]Gesundheit   [M]Müdigkeit   [H]Hunger   ||\n";
    cout << "|-----------------------||----------------------|\n";
    cout << "||       [F]Freude           [P]PrestigeCoins  ||\n";
    cout << "o===============================================o\n";
}

void shop::uiPlay() {
    system("cls");
    cout << "o===============================================o\n";
    cout << "|               [4] Spielsachen	             |\n";
    cout << "o===============================================o\n";
    cout << "|    [1] Teddy+10[F]    || [2] Spielzeug +20[F] |\n";
    cout << "|        [P]: 40        ||        [P]: 70       |\n";
    cout << "o-----------------------||----------------------o\n";
    cout << "|    [3] Lego +30[F]    || [4] Videogame +50[F] |\n";
    cout << "|        [P]: 100       ||          [P]: 170    |\n";
    cout << "o===============================================o\n";
    cout << "o===============================================o\n\n";
    cout << "||  [G]Gesundheit   [M]Müdigkeit   [H]Hunger   ||\n";
    cout << "|-----------------------||----------------------|\n";
    cout << "||       [F]Freude           [P]PrestigeCoins  ||\n";
    cout << "o===============================================o\n";
}
