#include "game.h"
#include <chrono>
#include <fstream>
#include <iostream>
#include <cstdlib>

using namespace std;
using namespace chrono;

int main() {
	setlocale(LC_ALL, "ru");
	system("chcp 1251 > nul");
	system("color F0");
	auto now = system_clock::now();
	auto seed = duration_cast<milliseconds>(now.time_since_epoch()).count();
	srand((unsigned int)seed);

	GameStatus game;
	LoadSettings(game);
	LoadQuestions(game);
	MainMenu(game);
	SaveSettings(game);
	return 0;
}