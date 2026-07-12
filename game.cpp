#include "game.h"
#include <iostream>
#include <iomanip>
#include <string>
#include <conio.h>
#include <Windows.h>

using namespace std;

void DisplayBoard(GameStatus& status) {
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	const int cellwidth = 16;
	cout << " ====================================================================================" << endl;
	for (int c = 0; c < 5; c++) {
		string catname = status.Board[0][c].category;
		int spaces = (cellwidth - catname.length()) / 2;
		if (spaces < 0) spaces = 0;
		cout << "|";
		for (int i = 0; i < spaces; i++)cout << " ";
		cout << catname;
		for (int i = 0; i < cellwidth - catname.length() - spaces; i++) cout << " ";
	}
	cout << "|" << endl;
	cout << " ====================================================================================" << endl;
	for (int r = 0; r < 5; r++) {
		for (int c = 0; c < 5; c++) {
			cout << "|";
			if (status.Board[r][c].isanswered) {
				string anssym = "---";
				int spaces = (cellwidth - anssym.length()) / 2;
				SetConsoleTextAttribute(hConsole, 248);
				for (int i = 0; i < spaces; i++) cout << " ";
				cout << anssym;
				for (int i = 0; i < cellwidth - spaces - anssym.length(); i++) cout << " ";
				SetConsoleTextAttribute(hConsole, 240);
			}
			else {
				string pointstext = to_string(status.Board[r][c].points);
				int spaces = (cellwidth - pointstext.length()) / 2;
				for (int i = 0; i < spaces; i++) cout << " ";
				SetConsoleTextAttribute(hConsole, 241);
				cout << pointstext;
				SetConsoleTextAttribute(hConsole, 240);
				for (int i = 0; i < cellwidth - spaces - pointstext.length(); i++) cout << " ";
			}
		}
		cout << "|" << endl;
		cout << " ------------------------------------------------------------------------------------" << endl;
	}
}

int SelectQuestion(GameStatus& status, int& row, int& col) {
	while (true) {
		cout << "\n=================================================================================" << endl;
		cout << (status.language == Language::Russian ? " ХОД ИГРОКА: " : "TURN OF PLAYER : ") << status.players[status.indexcurplayer].name <<
			(status.language == Language::Russian ? " | Очки: " : " | Score: ") << status.players[status.indexcurplayer].score << endl;
		cout << "---------------------------------------------------------------------------------" << endl;
		cout << (status.language == Language::Russian ? " Выберите вопрос (введите номер категории 1-5 и номер строки сложности 1-5):(Или введите 0 вместо категории, чтобы открыть МЕНЮ ПАУЗЫ)" : " Choose a question (enter category 1-5 and difficulty row 1-5):(Or enter 0 instead of category to open PAUSE MENU)") << endl;
		cout << (status.language == Language::Russian ? " Номер КАТЕГОРИИ (столбец): " : " CATEGORY number (column): ");
		int inputcat;
		cin >> inputcat;
		if (cin.fail()) {
			cin.clear();
			cin.ignore(1000, '\n');
			cout << (status.language == Language::Russian ? " Ошибка: Вводите только числа!" : " Error: Enter numbers only!") << endl;
			continue;
		}
		if (inputcat == 0) return 0;
		cout << (status.language == Language::Russian ? " Номер СЛОЖНОСТИ (строка): " : " DIFFICULTY number (row): ");
		int inputpower;
		cin >> inputpower;
		if (cin.fail()) {
			cin.clear();
			cin.ignore(1000, '\n');
			cout << (status.language == Language::Russian ? " Ошибка: Вводите только числа!" : " Error: Enter numbers only!") << endl;
			continue;
		}
		if (inputcat < 1 || inputcat > 5 || inputpower < 1 || inputpower >5) {
			cout << (status.language == Language::Russian
				? " Ошибка: Номера должны быть в диапазоне от 1 до 5!"
				: " Error: Numbers must be between 1 and 5!") << endl;
			continue;
		}
		int r = inputpower - 1;
		int c = inputcat - 1;
		if (status.Board[r][c].isanswered) {
			cout << (status.language == Language::Russian
				? " Ошибка: Этот вопрос уже был сыгран! Выберите другой."
				: " Error: This question has already been answered! Choose another.") << endl;
			continue;
		}
		row = r;
		col = c;
		return 1;
	}
}

string ProcessString(string s) {
	while (!s.empty() && isspace(s.front())) s.erase(s.begin());
	while (!s.empty() && isspace(s.back())) s.pop_back();
	for (size_t i = 0; i < s.length(); i++) s[i] = tolower(s[i]);
	return s;
}

bool AnswerTimer(string& answer, GameStatus& status) {
	if (_kbhit()) (void)_getch();
	bool isRu = (status.language == Language::Russian);
	int maxseconds = 30;
	if (status.speed == GameSpeed::Medium) maxseconds = 20;
	else if (status.speed == GameSpeed::Fast) maxseconds = 10;
	cout << (isRu ? "У вас " : "You have ") << maxseconds << (isRu ? " секунд" : " seconds") << endl;
	cout << (isRu ? "Ваш ответ: " : "Your answer: ");
	clock_t start = clock();
	string input = "";
	int sym;
	bool warned = false;
	if (maxseconds == 10 && status.soundon) {
		Beep(1000, 200);
		warned = true;
	}
	while (true) {
		clock_t now = clock();
		int past = (now - start) / CLOCKS_PER_SEC;
		int left = maxseconds - past;
		if (maxseconds > 10 && left == 10 && !warned) {
			warned = true;
			string curinput = input;
			cout << endl;
			system("color 06");
			cout << (isRu ? "Осталось 10 секунд" : "10 seconds left") << endl;
			if (status.soundon) Beep(1000, 200);
			Sleep(500);
			system("color F0");
			cout << (isRu ? "Ваш ответ: " : "Your answer: ") << curinput;
			input = curinput;
		}
		if (past >= maxseconds) {
			system("color F0");
			cout << endl << (isRu ? "Время вышло" : "Time is up") << endl;
			if (status.soundon) Beep(500, 200);
			Sleep(500);
			system("color F0");
			return false;
		}
		if (_kbhit()) {
			sym = _getch();
			if (sym == '\r') { cout << endl; break; }
			else if (sym == 8) {
				if (!input.empty()) { input.pop_back(); cout << "\b \b"; }
			}
			else if (sym >= 32) { input += char(sym); cout << char(sym); }
		}
	}
	answer = input;
	return true;
}

bool CheckAnswer(string playerAnswer, string correctAnswer) {
	return ProcessString(playerAnswer) == ProcessString(correctAnswer);
}

void EndGame(GameStatus& status) {
	system("cls");
	bool isRu = (status.language == Language::Russian);

	cout << "=======================================" << endl;
	cout << (isRu ? "         ИГРА ОКОНЧЕНА!          " : "          GAME OVER!              ") << endl;
	cout << "=======================================" << endl;
	cout << (isRu ? "ИТОГОВЫЕ РЕЗУЛЬТАТЫ:" : "FINAL RESULTS:") << endl;
	cout << "---------------------------------------" << endl;

	for (int i = 0; i < 2; i++) {
		cout << status.players[i].name << ": "
			<< status.players[i].score << (isRu ? " очков" : " points")
			<< " | " << (isRu ? "Правильных: " : "Correct: ")
			<< status.players[i].correctansweres << endl;
	}

	cout << "---------------------------------------" << endl;

	if (status.players[0].score > status.players[1].score) {
		cout << (isRu ? "ПОБЕДИТЕЛЬ: " : "WINNER: ") << status.players[0].name << "!" << endl;
	}
	else if (status.players[1].score > status.players[0].score) {
		cout << (isRu ? "ПОБЕДИТЕЛЬ: " : "WINNER: ") << status.players[1].name << "!" << endl;
	}
	else {
		cout << (isRu ? "НИЧЬЯ!" : "DRAW!") << endl;
	}

	// Добавляем рекорды
	AddRecord(status, status.players[0].name, status.players[0].score, status.players[0].correctansweres);
	AddRecord(status, status.players[1].name, status.players[1].score, status.players[1].correctansweres);

	cout << "=======================================" << endl;
	Wait(status);
}

void StartGame(GameStatus& status) {
	int selectpower = -1;
	int selectcol = -1;
	while (true) {
		system("cls");
		DisplayBoard(status);
		bool allAnswered = true;
		for (int r = 0; r < 5; r++) {
			for (int c = 0; c < 5; c++) {
				if (!status.Board[r][c].isanswered) {
					allAnswered = false;
					break;
				}
			}
			if (!allAnswered) break;
		}

		if (allAnswered) {
			EndGame(status);  // показываем итоги, сохраняем рекорды
			return;           // выходим из StartGame, возвращаемся в главное меню
		}
		int res = SelectQuestion(status, selectpower, selectcol);
		if (res == 0) {
			int pausechoice = PauseMenu(status);
			if (pausechoice == 1) continue;
			if (pausechoice == 0) return;
		}
		if (res == 1) {
			ProcessQuestion(status, selectpower, selectcol);
		}
	}
}

void ProcessQuestion(GameStatus& status, int row, int col) {
	system("cls");
	string separator = "======================================================================";
	bool isRu = (status.language == Language::Russian);
	Question& q = status.Board[row][col];
	cout << separator << endl;
	cout << (isRu ? "Категория: " : "Category: ") << q.category << endl;
	cout << (isRu ? "Стоимость: " : "Cost: ") << q.points << endl;
	cout << separator << endl;
	cout << (isRu ? "Вопрос: " : "Question: ") << q.textquestion << endl;
	
	int playerB = (status.indexcurplayer + 1) % 2;
	bool playerAcorrect = false;

	string answerA = "";
	if (AnswerTimer(answerA, status) && CheckAnswer(answerA, status.Board[row][col].textanswer)) {
		system("color 72");
		cout << (isRu ? "ПРАВИЛЬНО! +" : "CORRECT! +") << status.Board[row][col].points << (isRu ? " очков" : " points") << endl;
		status.players[status.indexcurplayer].score += status.Board[row][col].points;
		if (status.soundon) Beep(1500, 300);
		Sleep(500);
		system("color F0");
		playerAcorrect = true;
	}
	else {
		system("color 74"); // Красный экран
		cout << (isRu ? "Неправильно" : "Wrong") << endl;
		if (status.soundon) Beep(500, 300);
		Sleep(500);
		system("color F0");
	}
	if (!playerAcorrect) {
		cout << "\n" << status.players[playerB].name << (isRu ? " желаете ответить за половину баллов? (д/н): " : " want to answer for half points? (y/n): ");
		char confirm;
		cin >> confirm;
		cin.ignore(1000, '\n');

		if (confirm == 'д' || confirm == 'Д' || confirm == 'Y' || confirm == 'y') {
			string answerB = "";
			if (AnswerTimer(answerB, status) && CheckAnswer(answerB, status.Board[row][col].textanswer)) {
				system("color 72");
				cout << (isRu ? "ПРАВИЛЬНО! +" : "CORRECT! +") << status.Board[row][col].points / 2 << (isRu ? " очков" : " points") << endl;

				status.players[playerB].score += status.Board[row][col].points / 2; // Начисляем Игроку Б половину

				if (status.soundon) Beep(1500, 300);
				Sleep(500);
				system("color F0");
			}
			else {
				system("color 74");
				cout << (isRu ? "Неправильно" : "Wrong") << endl;
				if (status.soundon) Beep(500, 300);
				Sleep(500);
				system("color F0");
				cout << (isRu ? "Правильный ответ: " : "Correct answer: ") << status.Board[row][col].textanswer << endl;
			}
		}
		else cout << (isRu ? "Правильный ответ: " : "Correct answer: ") << status.Board[row][col].textanswer << endl;
	}
	status.indexcurplayer = playerB;
	status.Board[row][col].isanswered = true;
	Wait(status);
}

int PauseMenu(GameStatus& status) {
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	bool isRu = status.language == Language::Russian;
	int activeitem = 1;
	while (true) {
		system("cls");
		cout << "=======================================" << endl;
		cout << (isRu ? "            МЕНЮ ПАУЗЫ                 "
			: "            PAUSE MENU                 ") << endl;
		cout << "=======================================" << endl;
		SetConsoleTextAttribute(hConsole, activeitem == 1 ? 243 : 240);
		cout << (isRu ? " 1. Продолжить игру" : " 1. Continue Game") << endl;
		SetConsoleTextAttribute(hConsole, activeitem == 2 ? 243 : 240);
		cout << (isRu ? " 2. Сохранить игру" : " 2. Save Game") << endl;
		SetConsoleTextAttribute(hConsole, activeitem == 0 ? 243 : 240);
		cout << (isRu ? " 0. Выйти в Главное меню" : " 0. Exit to Main Menu") << endl;
		SetConsoleTextAttribute(hConsole, 240);
		cout << "=======================================" << endl;
		int key = _getch();
		if (key == 224) {
			int arrow = _getch();
			activeitem = MoveCursor(activeitem, 2, arrow);
		}
		else if (key == 13) {
			if (activeitem == 1) return 1;
			if (activeitem == 2) { SaveGame(status); Wait(status); }
			if (activeitem == 0) return 0;
		}
	}
}
