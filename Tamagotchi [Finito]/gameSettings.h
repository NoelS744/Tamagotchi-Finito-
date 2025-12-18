//gameSettings.h
#pragma once


using namespace std;

class tamagotchiFromUser;
class inputQueue;



class gameSettings
{

public:

	int schwierigkeit;
	int CooldownForStatsDecrease;
	bool funSettings;
	bool timer;
	bool godmode;
	bool infiniteMoney;
	double speedMultiplier;

	gameSettings();

	void UI(tamagotchiFromUser&);

	int userChoice(tamagotchiFromUser&, inputQueue&);

	int diffBasedStatsDecreaseCooldown();

	int funSettingsChoice(int, inputQueue&);
};



