#pragma once

#include <string>

class gameSettings;
class user;
class inputQueue;

class tamagotchiFromUser
{
public:
	std::string name;
	std::string tier;

	int gesundheit;
	int müdigkeit;
	int hunger;
	int freude;
	int level;

	bool isAlive;

	tamagotchiFromUser();

	void statsRandomizer(gameSettings& u);

	void printStats(const user& player, const gameSettings& m_settings);

	size_t handleItemSelection(user& player, inputQueue& q, size_t maxIndex, const std::string& inventoryType);
	// Hinzuf�gen der inputQueue zu den Methoden f�r Item-Auswahl
	void füttern(user& a, inputQueue& q);
	void spielen(user& a, inputQueue& q);
	void schlafen(user& a, inputQueue& q);
	void heilen(user& a, inputQueue& q);
};