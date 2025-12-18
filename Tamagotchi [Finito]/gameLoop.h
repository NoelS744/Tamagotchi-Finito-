//gameLoop.h
#pragma once

class tamagotchiFromUser;
class gameSettings;
class user;
class inputQueue;

class gameLoop
{
public:
	void run(tamagotchiFromUser& m_userTamagotchi, gameSettings& m_gameSettings, user& v, inputQueue& a);

	int userLeveUpCalculation(gameSettings& i);

	void correctTimerCount(user& u, gameSettings l);

	void gameOverUI(const user& m_player, tamagotchiFromUser w, int overallProfit);

	void gameLogic(int levelUpgradeValue, int currentCoinProfit, int& overallProfit, user& u, gameSettings& a, tamagotchiFromUser& b, inputQueue& y);

	bool verifyForGameOver(const tamagotchiFromUser& m_userTamagotchi, user& m_player, const gameSettings& m_gameSettings, int overallProfit, inputQueue& q);
	void gameOverUiUserInput(user& m_player, inputQueue& q);

	void statDecay(tamagotchiFromUser& z);
	void runStatDecay(tamagotchiFromUser& m_userTamagotchi, gameSettings& m_gameSettings, user& m_player, inputQueue& q);
};
