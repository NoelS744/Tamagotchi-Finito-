#include "gameLoop.h"
//gameLoop.cpp
#include "gameLoop.h"
#include "tamagotchiFromUser.h"
#include "gameSettings.h"
#include "user.h"
#include "inputQueue.h"

#include <iostream>
#include <chrono>   //library für sleep funktion
#include <thread>   //für thread sleep wegen multithreading

using namespace std;

void gameLoop::run(tamagotchiFromUser& m_userTamagotchi, gameSettings& m_gameSettings, user& m_player, inputQueue& m_inputQueue) {
    int levelUpgradeValue = 0;
    int currentCoinEarnings = 5;
    int overallProfit = 0;
    m_userTamagotchi.isAlive = true;
    m_userTamagotchi.level = 0;
    m_player.userInGameTimeMS = 0;
    m_player.userInLevelTimeMS = 0;

    m_userTamagotchi.statsRandomizer(m_gameSettings);
    m_gameSettings.CooldownForStatsDecrease = m_gameSettings.diffBasedStatsDecreaseCooldown();

    // Dieser Thread ist für den automatischen Stat-Abfall, Timer-Update und Level-Up zuständig.
    std::thread statDecayThread(&gameLoop::runStatDecay, this, std::ref(m_userTamagotchi), std::ref(m_gameSettings), std::ref(m_player), std::ref(m_inputQueue)); // <-- Thread-Objekt wird erstellt und gestartet

    do {
        // Die Hauptschleife ruft nur noch die GameLogic für User-Aktionen auf
        gameLogic(levelUpgradeValue, currentCoinEarnings, overallProfit, m_player, m_gameSettings, m_userTamagotchi, m_inputQueue);

    } while (m_userTamagotchi.isAlive == true);

    // Warten, bis der Stat-Decay-Thread beendet ist (nach GameOver)
    statDecayThread.join();

    m_player.score = 0;
}

void gameLoop::gameLogic(int levelUpgradeValue, int currentCoinProfit, int& overallProfit, user& m_player, gameSettings& m_gameSettings, tamagotchiFromUser& m_userTamagotchi, inputQueue& current_inputQueue) {
    int actionInput = -1;


    // tryPop ist NICHT BLOCKIEREND
    if (current_inputQueue.tryPop(actionInput)) {
        switch (actionInput) {
        case 1:
            m_userTamagotchi.heilen(m_player, current_inputQueue);
            break;
        case 2:
            m_userTamagotchi.schlafen(m_player, current_inputQueue);
            break;
        case 3:
            m_userTamagotchi.füttern(m_player, current_inputQueue);
            break;
        case 4:
            m_userTamagotchi.spielen(m_player, current_inputQueue);
            break;
        case 0:
            m_userTamagotchi.gesundheit = 0; // Tamagotchi umbringen für verlassen
            break;
        default:
            cout << "Ungültige Aktion!\n";
            break;
        }
    }


    // Wir lassen den Haupt-Thread kurz schlafen, damit er nicht zu viel CPU verbraucht, 
    // wenn keine User-Aktion anliegt.
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
}



void gameLoop::correctTimerCount(user& m_player, gameSettings m_gameSettings) {
    int counterConverter = 0;

    // ein korrigierte Zeitverschiebung
    // 1000 ist der Basis-Tick, cooldown ist die tatsächliche Wartezeit

    counterConverter += 1000 - m_gameSettings.CooldownForStatsDecrease;


    m_player.userInGameTimeMS += 1000;
    m_player.userInGameTimeMS -= counterConverter;

    m_player.userInLevelTimeMS += 1000;
    m_player.userInLevelTimeMS -= counterConverter;
    m_player.timerConverted = true;
}

void gameLoop::gameOverUI(const user& m_player, tamagotchiFromUser m_tamagotchi, int overallProfit) {
    system("cls");
    cout << "o==========================================o\n";
    cout << "|        ??     ! Game Over !     ??       |\n";
    cout << "o==========================================o\n";
    cout << "|                  (U_U.)                  |\n";
    cout << "o------------------------------------------o\n";
    cout << "| --- [0] Retry | [1] Home | [2] Quit  --- |\n";
    cout << "o------------------------------------------o\n";

    if (m_tamagotchi.gesundheit == 0)
    {
        cout << "| Dein Tamagotchi ist Gestorben...         |";
    }
    else if (m_tamagotchi.müdigkeit == 0)
    {
        cout << "| Dein Tamagotchi schläft nun für immer...|";
    }
    else if (m_tamagotchi.freude == 0)
    {
        cout << "| Dein Tamagotchi ist Depressiv geworden...|";
    }
    else if (m_tamagotchi.hunger == 0)
    {
        cout << "| Dein Tamagotchi ist Verhungert...        |";
    }

    cout << "\n";
    cout << "o==========================================o\n\n";

    cout << "o==========================================o\n";
    cout << "|[P] +" << overallProfit << "!       [P]current: " << m_player.prestigeCoins << "             |\n";
    cout << "o==========================================o\n";



}

bool gameLoop::verifyForGameOver(const tamagotchiFromUser& m_userTamagotchi, user& m_player, const gameSettings& m_gameSettings, int overallProfit, inputQueue& q) {

    if ((m_userTamagotchi.gesundheit <= 0 || m_userTamagotchi.hunger >= 100 || m_userTamagotchi.freude <= 0 || m_userTamagotchi.müdigkeit >= 100)
        && m_gameSettings.godmode == false) {

        gameOverUI(m_player, m_userTamagotchi, overallProfit);
        m_player.prestigeCoins += overallProfit;

        gameOverUiUserInput(m_player, q);

        return false;
    }

    return true;
}

void gameLoop::runStatDecay(tamagotchiFromUser& m_userTamagotchi, gameSettings& m_settings, user& m_player, inputQueue& q) {

    int levelUpgradeValue;
    int currentCoinProfit = 5;
    int overallProfit = 0;

    while (m_userTamagotchi.isAlive) {

        // 1. Game Over prüfen und ggf. Thread beenden
        if (!verifyForGameOver(m_userTamagotchi, m_player, m_settings, overallProfit, q)) {
            m_userTamagotchi.isAlive = false;
            break; // Beendet den Thread, wenn Game Over
        }

        // 2. Level-Up-Berechnung
        levelUpgradeValue = m_player.userLeveUpCalculation(m_settings);

        // 3. Stat-Abfall
        statDecay(m_userTamagotchi);

        // 4. Stat-Anzeige NUR WENN BENUTZER NICHT BESCHÄFTIGT IST
        if (!m_player.isUserBusy) {
            m_userTamagotchi.printStats(m_player, m_settings);

            if (m_player.timerConverted == false) {
                cout << "!! GO !!";
            }

        }

        // 5. Warten (entsprechend dem Cooldown)
        int cooldown = m_settings.CooldownForStatsDecrease / m_settings.speedMultiplier;
        std::this_thread::sleep_for(std::chrono::milliseconds(cooldown));
        m_player.timerConverted = false; // weil durch sleep die Zeit ungültig ist

        // 6. Level-Up-Check
        m_player.userInLevelTimeMS += m_settings.CooldownForStatsDecrease;

        // 7. Timer-Korrektur und Count
        correctTimerCount(m_player, m_settings); // Timer-Update

        if (m_player.userInLevelTimeMS >= levelUpgradeValue) {
            // Level-Up-Logik 
            m_settings.CooldownForStatsDecrease -= m_settings.schwierigkeit * 30;

            m_userTamagotchi.level++;
            m_player.userInLevelTimeMS = 0;


            // Wenn der User busy ist, wird der print levelup übersprungen.
            if (!m_player.isUserBusy) {
                cout << "\n\nDein Tamagotchi erreicht Level [" << m_userTamagotchi.level << "]!\n";
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(500));

            overallProfit += currentCoinProfit;
            m_player.score += currentCoinProfit;
            currentCoinProfit += m_settings.schwierigkeit * 4;
        }

    }
}

void gameLoop::statDecay(tamagotchiFromUser& m_userTamagotchi) {

    m_userTamagotchi.hunger += 1;
    m_userTamagotchi.müdigkeit += 1;
    m_userTamagotchi.freude -= 1;
    m_userTamagotchi.gesundheit -= 1;

}

void gameLoop::gameOverUiUserInput(user& m_player, inputQueue& q) {

    int input;

    input = q.pop();

    switch (input) {
    case 0:
        m_player.inGame = true;
        m_player.inHomeScreen = false; // Zur Sicherheit
        break;
    case 1:
        m_player.inHomeScreen = true;
        m_player.inGame = false; // Zur Sicherheit
        break;
    case 2:
        m_player.inRun = false; // Spiel beenden
        m_player.inGame = false; // Zur Sicherheit
        break;

    default:
        cout << "Error in gameOver input handling!";
    }
}
