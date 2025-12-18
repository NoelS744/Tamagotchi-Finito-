//homeScreen.cpp
#include "homeScreen.h"
#include <iostream>

#include "user.h"
#include "inputQueue.h"

using namespace std;

homeScreen::homeScreen() {};

void homeScreen::UI(const user& m_player) {
	system("cls");

	cout << "o=========================================o\n";
	cout << "|	   !! WELCOME TO TAMAGOTCHI !!    |  [P] Balance: " << m_player.prestigeCoins << "\n";
	cout << "o=========================================o\n";
	cout << "|                 (o^_^o)                 |\n";
	cout << "o-----------------------------------------o\n";
	cout << "| [1] Neues Spiel starten                 |\n";
	cout << "| [2] Shop                                |\n";
	cout << "| [3] Settings                            |\n";
	cout << "| [0] Beenden                             |\n";
	cout << "o-----------------------------------------o\n\n";

	cout << "> ";
}

void homeScreen::inputHandler(user& user, inputQueue& q) {
	int input = q.pop();


	switch (input) {
		{
	case 1:
		user.inGame = true;
		break;

	case 2:
		user.inShop = true;
		break;

	case 3:
		user.inSettings = true;
		break;

	case 0:
		user.inRun = false;
		break;

	default:
		cout << "Ung�ltige Eingabe! Bitte erneut versuchen.\n";
		std::this_thread::sleep_for(std::chrono::milliseconds(1000)); // Damit lesbar bleibt
		return;
		break;
		}


	}
	if (input <= 3) {
		user.inHomeScreen = false;
		input += 5;
	}
}

int homeScreen::getValidatedInt(int min, int max, inputQueue& inputQueueInHomeScreen) {

	int value;

	while (true) {
		cout << "\n> ";
		value = inputQueueInHomeScreen.pop();



		if (value < min || value > max) {
			cout << "Bitte eine Zahl zwischen " << min << " und " << max << " eingeben.\n";
			// Hier geht die Schleife in die n�chste Iteration, um auf den n�chsten Input zu warten.
			continue;
		}

		else {
			return value; // g�ltige Zahl
		}
	}
}



