//homeScreen.h
#pragma once

#include <string>
#include <queue> 
#include <mutex>
#include <condition_variable>

class inputQueue;
class user;

class homeScreen
{
public:
	homeScreen();
	void UI(const user& m_player);

	void inputHandler(user&, inputQueue& q);

	int getValidatedInt(int min, int max, inputQueue& u);

};

