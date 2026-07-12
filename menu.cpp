#include "game.h"
#include <iostream>
#include <cstdlib>
#include <conio.h>
#include <windows.h>

using namespace std;

void Wait(GameStatus& status) {
	if (status.language == Language::Russian) {
		cout << "\nНажмите любую клавишу для продолжения...";
	}
	else {
		cout <<  "\nPress any key to continue...";
	}
	(void)_getch();
}

int MoveCursor(int activeItem, int maxItem, int arrowkey) {
	if (arrowkey == 72) {
		if (activeItem == 1) return 0;
		if (activeItem == 0) return maxItem;
		return activeItem - 1;
	}
	else if (arrowkey == 80) {
		if (activeItem == maxItem) return 0;
		else if (activeItem == 0) return 1;
		return activeItem + 1;
	}
	return activeItem;
}

void MainMenu(GameStatus& status) {
	HANDLE hconsole = GetStdHandle(STD_OUTPUT_HANDLE);
	int activeItem = 1;
	MenuAction menuactions[] = {
		ExitGame,
		NewGame,
		LoadGame,
		SettingsMenu,
		ShowRecords
	};
	while (true) {
		system("cls");
			cout << "=======================================" << endl;
			cout << (status.language == Language::Russian ? "              СВОЯ ИГРА                "
				: "              OWN GAME                 ") << endl;
			cout << "=======================================" << endl;
			SetConsoleTextAttribute(hconsole, activeItem == 1 ? 243 : 240);
			cout << (status.language == Language::Russian ? " 1. Новая игра" : " 1. New Game") << endl;
			SetConsoleTextAttribute(hconsole, activeItem == 2 ? 243 : 240);
			cout << (status.language == Language::Russian ? " 2. Загрузить игру" : " 2. Load Game") << endl;
			SetConsoleTextAttribute(hconsole, activeItem == 3 ? 243 : 240);
			cout << (status.language == Language::Russian ? " 3. Настройки" : " 3. Settings") << endl;
			SetConsoleTextAttribute(hconsole, activeItem == 4 ? 243 : 240);
			cout << (status.language == Language::Russian ? " 4. Лучшие результаты" : " 4. Top Scores") << endl;
			SetConsoleTextAttribute(hconsole, 240);
			cout << "---------------------------------------" << endl;
			SetConsoleTextAttribute(hconsole, activeItem == 0 ? 243 : 240);
			cout << (status.language == Language::Russian ? " 0. Выход" : " 0. Exit") << endl;
			SetConsoleTextAttribute(hconsole, 240);
			cout << "=======================================" << endl;
			int key = _getch();
			if (key == 224) {
				int arrow = _getch();
				activeItem = MoveCursor(activeItem, 4, arrow);
			}
			else if (key == 13) {
				menuactions[activeItem](status);
				system("cls");
				continue;
			}
		}
}

void NewGame(GameStatus& status) {
	system("cls");
	cout << "=======================================" << endl;
	cout << (status.language == Language::Russian ? "          РЕГИСТРАЦИЯ ИГРОКОВ          "
		: "          PLAYER REGISTRATION          ") << endl;
	cout << "=======================================" << endl;
	cin.ignore(1000, '\n');
	cout << (status.language == Language::Russian ? "Введите имя первого игрока: " : "Enter name for Player 1: ");
	getline(cin, status.players[0].name);
	if (status.players[0].name.empty()) {
		status.players[0].name = (status.language == Language::Russian ? "Игрок 1" : "Player 1");
	}
	cout << (status.language == Language::Russian ? "Введите имя второго игрока: " : "Enter name for Player 2: ");
	getline(cin, status.players[1].name);
	if (status.players[1].name.empty()) {
		status.players[1].name = (status.language == Language::Russian ? "Игрок 2" : "Player 2");
	}
	for (int i = 0; i < 2; i++) {
		status.players[i].score = 0;
		status.players[i].correctansweres = 0;
		status.players[i].ishintused = false;
	}
	status.indexcurplayer = rand() % 2;
	for (int r = 0; r < 5; r++) {
		int targetPoints = (r + 1) * 10;
		for (int c = 0; c < 5; c++) {
			vector <int>indexis;
			for (int i = 0; i < (int)status.questionBank[c].size(); i++) {
				if (status.questionBank[c][i].points == targetPoints)
					indexis.push_back(i);
			}
			if (indexis.empty()) {
				status.Board[r][c].textquestion = (status.language == Language::Russian ? "Нет вопросов с такой стоимостью" : " No question found in file with this points value!");
				status.Board[r][c].points = targetPoints;
				status.Board[r][c].isanswered = true;
				continue;
			}
			int finalQuestionIndex = indexis[rand() % indexis.size()];
			status.Board[r][c] = status.questionBank[c][finalQuestionIndex];
			status.Board[r][c].qindex = finalQuestionIndex;
			status.Board[r][c].isanswered = false;
		}
	}
	cout << "\n=======================================" << endl;
	cout << (status.language == Language::Russian ? "Перваым ходит: " : "First turn: ");
	cout << status.players[status.indexcurplayer].name << endl;
	cout << "\n=======================================" << endl;
	StartGame(status);
	Wait(status);
}

void SettingsMenu(GameStatus& status) {
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	int activeItem = 1;
	while (true) {
		system("cls");
		cout << "=======================================" << endl;
		cout << (status.language == Language::Russian ? "              НАСТРОЙКИ                "
			: "              SETTINGS                 ") << endl;
		cout << "=======================================" << endl;
		SetConsoleTextAttribute(hConsole, activeItem == 1 ? 243 : 240);
		cout << (status.language == Language::Russian ? " 1. Скорость ответа: " : " 1. Answer Speed: ");
		switch (status.speed) {
		case GameSpeed::Slow:   cout << (status.language == Language::Russian ? "[Медленная (30 сек)]" : "[Slow (30 sec)]") << endl; break;
		case GameSpeed::Medium: cout << (status.language == Language::Russian ? "[Средняя (20 сек)]" : "[Medium (20 sec)]") << endl; break;
		case GameSpeed::Fast:   cout << (status.language == Language::Russian ? "[Быстрая (10 сек)]" : "[Fast (10 sec)]") << endl; break;
		}
		SetConsoleTextAttribute(hConsole, activeItem == 2 ? 243 : 240);
		cout << (status.language == Language::Russian ? " 2. Звук: " : " 2. Sound: ");
		if (status.language == Language::Russian) {
			cout << (status.soundon ? "[ВКЛЮЧЕН]" : "[ВЫКЛЮЧЕН]") << endl;
		}
		else {
			cout << (status.soundon ? "[ENABLED]" : "[DISABLED]") << endl;
		}
		SetConsoleTextAttribute(hConsole, activeItem == 3 ? 243 : 240);
		cout << (status.language == Language::Russian ? " 3. Язык интерфейса: [РУССКИЙ]"
			: " 3. Language: [ENGLISH]") << endl;
		SetConsoleTextAttribute(hConsole, 240);
		cout << "---------------------------------------" << endl;
		SetConsoleTextAttribute(hConsole, activeItem == 0 ? 243 : 240);
		cout << (status.language == Language::Russian ? " 0. Назад в главное меню"
			: " 0. Back to main menu") << endl;
		SetConsoleTextAttribute(hConsole, 240);
		cout << "=======================================" << endl;
		int key = _getch();
		if (key == 224) { // Если нажата стрелочка
			int arrow = _getch();
			activeItem = MoveCursor(activeItem, 3, arrow);
		}
		else if (key == 13) {
			switch (activeItem) {
			case 1: { // ПОДМЕНЮ ВЫБОРА СКОРОСТИ 
				int activeSpeed = 1; 
				while (true) {
					system("cls");
					cout << "=======================================" << endl;
					cout << (status.language == Language::Russian ? "          ВЫБОР СКОРОСТИ ОТВЕТА         "
						: "          CHOOSE ANSWER SPEED          ") << endl;
					cout << "=======================================" << endl;
					SetConsoleTextAttribute(hConsole, activeSpeed == 1 ? 243 : 240);
					cout << (status.language == Language::Russian ? " 1. Медленная (30 сек)" : " 1. Slow (30 sec)") << endl;
					SetConsoleTextAttribute(hConsole, activeSpeed == 2 ? 243 : 240);
					cout << (status.language == Language::Russian ? " 2. Средняя (20 сек)" : " 2. Medium (20 sec)") << endl;
					SetConsoleTextAttribute(hConsole, activeSpeed == 3 ? 243 : 240);
					cout << (status.language == Language::Russian ? " 3. Быстрая (10 сек)" : " 3. Fast (10 sec)") << endl;
					SetConsoleTextAttribute(hConsole, 240);
					cout << "---------------------------------------" << endl;
					SetConsoleTextAttribute(hConsole, activeSpeed == 0 ? 243 : 240);
					cout << (status.language == Language::Russian ? " 0. Назад" : " 0. Back") << endl;
					SetConsoleTextAttribute(hConsole, 240);
					cout << "=======================================" << endl;
					int speedKey = _getch();
					if (speedKey == 224) {
						int speedArrow = _getch();
						activeSpeed = MoveCursor(activeSpeed, 3, speedArrow);
					}
					else if (speedKey == 13) {
						if (activeSpeed == 0) break; 

						switch (activeSpeed) {
						case 1: status.speed = GameSpeed::Slow; break;
						case 2: status.speed = GameSpeed::Medium; break;
						case 3: status.speed = GameSpeed::Fast; break;
						}
						break;
					}
				}
				break;
			}
			case 2:
				status.soundon = !status.soundon;
				break;
			case 3:
				status.language = (status.language == Language::Russian) ? Language::English : Language::Russian;
				LoadQuestions(status);
				SaveSettings(status);
				break;
			case 0:
				SaveSettings(status);
				return;
			}
		}
	}
}


void ExitGame(GameStatus& status) {
	cout << (status.language == Language::Russian ? "До свидания!" : "Goodbye!") << endl;
	exit(0);
}