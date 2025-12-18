//main.cpp
#include "homeScreen.h"
#include "user.h"
#include "gameSettings.h"
#include "tamagotchiFromUser.h"
#include "gameLoop.h"
#include "InputQueue.h"
#include "shop.h"

#include <iostream>
#include <thread>
#include <limits>
#include <numeric>

using namespace std;

user current_player;
homeScreen current_homescreen;
gameLoop current_game;
gameSettings current_settings;
tamagotchiFromUser current_tamagotchiUser;
inputQueue current_inputQueue;
shop current_shop;
Item item;

void inputThreadFunction(inputQueue& inputQ) {
	int x;

	while (current_player.inRun == true) {
		if (std::cin >> x) {
			inputQ.push(x);
		}
		else {
			// Wenn einlesen fehlgeschlagen
			std::cin.clear();
			std::cin.ignore(10000, '\n');
			std::cout << "Ungültige Eingabe! Bitte eine Zahl eingeben.\n";
		}
	}

}


int main() {

	thread inputThread(inputThreadFunction, std::ref(current_inputQueue));

	int userInput;

	while (current_player.inRun == true) {

		while (current_player.inHomeScreen == true) {
			current_homescreen.UI(current_player);


			current_homescreen.inputHandler(current_player, current_inputQueue);
		}

		while (current_player.inGame == true) {

			current_game.run(current_tamagotchiUser, current_settings, current_player, current_inputQueue);
		}

		while (current_player.inSettings == true) {
			current_settings.UI(current_tamagotchiUser);
			current_player.inSettings = current_settings.userChoice(current_tamagotchiUser, current_inputQueue);

			current_player.inHomeScreen = !current_player.inSettings; // Kehrt den wert (true/false) um. 
		}

		while (current_player.inShop == true) {
			current_shop.UI(current_player);
			current_shop.inputHandler(current_player, current_inputQueue, current_settings);
		}


	}
	inputThread.join();
}