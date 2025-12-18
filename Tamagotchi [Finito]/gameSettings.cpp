//gameSettings.cpp
#include "gameSettings.h"
#include "tamagotchiFromUser.h"
#include "inputQueue.h"

#include <iostream>

using namespace std;

class tamagotchiFromUser; // Forward declaration

gameSettings::gameSettings() : timer(false), godmode(false), CooldownForStatsDecrease(1000), schwierigkeit(1), infiniteMoney(false), speedMultiplier(1), funSettings(false) {};

void gameSettings::UI(tamagotchiFromUser& u) {
	system("cls");


	cout << "o============================o\n";
	cout << "|        ---Settings---      |\n";
	cout << "o============================o\n";
	cout << "|[1] Tier: " << u.tier << "              |\n";
	cout << "|--------------------------- |\n";
	cout << "|[2] Spitzname: " << u.name << "          | \n";
	cout << "|--------------------------- |\n";

	cout << "|[3] Schwierigkeit: ";

	switch (schwierigkeit) {
	case 1: cout << "Einfach  |\n";
		break;
	case 2: cout << "Mittel   |\n";
		break;
	case 3: cout << "Schwer   |\n";
		break;
	}
	cout << "o----------------------------o\n";

	if (funSettings == false) {
		cout << "|[4] Fun Settings  ()        |\n";
		cout << "o----------------------------o\n";
		cout << "|[0] Exit                    |\n";
		cout << "o----------------------------o\n";
	}
	else {
		cout << "|[4] Fun Settings  (         |\n";
		cout << "|----------------------------|\n";
		cout << "|- [5] Timer: " << (timer ? "An " : "Aus") << "            |\n";
		cout << "|----------------------------|\n";
		cout << "|- [6] God Mode: " << (godmode ? "An " : "Aus") << "         |\n";
		cout << "|----------------------------|\n";
		cout << "|- [7] Infinte Money: " << (infiniteMoney ? "An " : "Aus") << "    |\n";
		cout << "|----------------------------|\n";
		cout << "|- [8] Speed Increase x" << speedMultiplier << "     |\n";
		cout << "|----------------------------|\n";
		cout << "| )                          |\n";
		cout << "o----------------------------o\n";
		cout << "|[0] Exit                    |\n";
		cout << "o----------------------------o\n";
	}
}

int gameSettings::userChoice(tamagotchiFromUser& tamagotchi, inputQueue& q) {
	int input = q.pop();

	switch (input) {
	case 1: {
		int inputTier;
		cout << "[1] Hund [2] Katze [3] Maus\n";
		inputTier = q.pop();
		if (inputTier == 1) tamagotchi.tier = "Hund";
		else if (inputTier == 2) tamagotchi.tier = "Katze";
		else if (inputTier == 3) tamagotchi.tier = "Maus";
		else cout << "Ungültiger Input.\n";
		break;
	}
	case 2:
		cout << "Gebe den Spitznamen deines Tamagotchis ein:\n>";
		cin >> tamagotchi.name;
		break;

	case 3:
		cout << "Gib deine Schwierigkeit ein [1] Einfach [2] Mittel [3] Schwer\n>";
		schwierigkeit = q.pop();
		break;

	case 4:
		funSettings = !funSettings;
		break;

	case 5:
		timer = !timer;
		break;
	case 6:
		godmode = !godmode;
		break;
	case 7:
		infiniteMoney = !infiniteMoney;
		break;
	case 8:
		cout << "Gebe ein Speed Multiplier ein:\n> x";
		speedMultiplier = q.pop();
	case 0:
		return false;
		break;

	default:
		cout << "Ung�ltige Eingabe.\n";
		std::this_thread::sleep_for(std::chrono::milliseconds(500));
		break;

	}
}

int gameSettings::diffBasedStatsDecreaseCooldown() {

	return { 1000 - (schwierigkeit * 50) };
	//cooldown base Value je nach schwierigkeit
}

