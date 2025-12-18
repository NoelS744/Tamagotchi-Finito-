#pragma once

#include <string>
#include <vector>
#include <iostream> // <-- NEU: f�r cout in den Display-Methoden
#include <atomic>
using namespace std;

class gameSettings;

struct Item {
	string name;
	int wert;
};

struct tamagotchiEntity {
	string name;
	int maxStats, minStats; // Verändert das min/max der Stats
	double stdActionStatMulti; // Verändert die Standart aktions werte
};

class user {

public:
	vector<Item> inventoryForFood, inventoryForToys, inventoryForBeds, inventoryForMeds;
	vector<tamagotchiEntity> inventoryForTamagotchi;

	int score, prestigeCoins, userPerRunProfit;
	bool inGame, inSettings, inShop, inHomeScreen, inRun;
	int userInGameTimeMS, userInLevelTimeMS, userLevelUpInXP;
	int userActionState;
	bool timerConverted;
	int speedMultiplier;

	std::atomic<bool> isUserBusy;

	user();

	int getUserINTInput();
	int userLeveUpCalculation(gameSettings& u);

	void giveDefaultItemsToUser();

	void addItemFood(const string& name, int wert);
	void displayInventoryFood();
	void removeItemFood(size_t index);

	void addItemToy(const string& name, int wert);
	void displayInventoryToy();
	void removeItemToy(size_t index);

	void addItemMed(const string& name, int wert);
	void displayInventoryMed();
	void removeItemMed(size_t index);

	void addItemBed(const string& name, int wert);
	void displayInventoryBed();
	void removeItemBed(size_t index);

};