#include "game.h"
#include <iostream>
#include <fstream>
#include <string>

using namespace std;

void LoadQuestions(GameStatus& status) {
	for (int i = 0; i < 5; i++) status.questionBank[i].clear();
	string filename = (status.language == Language::Russian ? "questions_ru.txt" : "questions_en.txt");
	ifstream file(filename);
	if (!file.is_open()) {
		cout << (status.language == Language::Russian ? "Не удалось открыть файл " : "Failed to open file ") << filename;
		return;
	}
	int curcategory = -1;
	int curPoints = 0;
	string categoriesRu[] = { "История", "Спорт", "Фильмы", "Кухня", "География" };
	string categoriesEn[] = { "History", "Sport", "Movies", "Kitchen", "Geography" };
	string line;
	while (getline(file, line)) {
		if (!line.empty() && line[line.length() - 1] == '\r') {
			line.erase(line.length() - 1);
		}
		if (line.empty()) continue;
		if (line.length() > 2 && line.substr(0, 2) == "==") {
			string catname = line.substr(2);
			curcategory = -1;
			for (int i = 0; i < 5; i++) {
				string target = (status.language == Language::Russian ? categoriesRu[i] : categoriesEn[i]);
				if (catname == target) {
					curcategory = i;
					break;
				}
			}
			continue;
		}
		if (line[0] == '#') {
			curPoints = stoi(line.substr(1));
			continue;
		}
		size_t delimetrpos = line.find('|');
		if (delimetrpos != string::npos && curcategory != -1) {
			string text = line.substr(0, delimetrpos);
			string ans = line.substr(delimetrpos + 1);
			Question q;
			q.category = (status.language == Language::Russian) ? categoriesRu[curcategory] : categoriesEn[curcategory];
			q.isanswered = false;
			q.points = curPoints;
			q.textanswer = ans;
			q.textquestion = text;
			status.questionBank[curcategory].push_back(q);
		}
	}
	file.close();
}

void SaveGame(GameStatus& status) {
	ofstream file("save.txt");
	bool isRu = status.language == Language::Russian;
	if (!file.is_open()) {
		cout << (isRu ? "\nОшибка: Не удалось сохранить игру!" : "\nError: Could not save the game!") << endl;
		return;
	}
	file << (int)status.language << endl;
	file << (int)status.speed << endl;
	file << (int)status.soundon << endl;
	file << (int)status.indexcurplayer << endl;
	for (int i = 0; i < 2; i++) {
		file << status.players[i].name << endl;
		file << status.players[i].score << endl;
		file << status.players[i].correctansweres << endl;
		file << status.players[i].ishintused << endl;
	}
	for (int r = 0; r < 5; r++) {
		for (int c = 0; c < 5; c++) {
			file << status.Board[r][c].isanswered << " " << status.Board[r][c].qindex << endl;
		}
	}
	file.close();
	cout << (isRu ? "\nИгра успешно сохранена!" : "\nGame successfully saved!") << endl;
}

void LoadGame(GameStatus& status) {
	system("cls");
	ifstream file("save.txt");
	bool isRu = (status.language == Language::Russian);
	if (!file.is_open()) {
		cout << "=======================================" << endl;
		cout << (isRu ? "   Ошибка: Файл сохранения не найден!  " : "   Error: Save file not found!       ") << endl;
		cout << "=======================================" << endl;
		Wait(status);
		return;
	}
	int templang;
	int tempspeed;
	file >> templang;
	file >> tempspeed;
	status.language = static_cast<Language>(templang);
	status.speed = static_cast<GameSpeed>(tempspeed);
	file >> status.soundon;
	file >> status.indexcurplayer;
	file.ignore();
	LoadQuestions(status);
	for (int i = 0; i < 2; i++) {
		getline(file, status.players[i].name);
		file >> status.players[i].score;
		file >> status.players[i].correctansweres;
		file >> status.players[i].ishintused;
		file.ignore();
	}
	for (int r = 0; r < 5; r++) {
		for (int c = 0; c < 5; c++) {
			bool isans;
			int qind;
			file >> isans >> qind;
			if (qind < status.questionBank[c].size()) {
				status.Board[r][c] = status.questionBank[c][qind];
				status.Board[r][c].qindex = qind;
				status.Board[r][c].isanswered = isans;
			}
		}
	}
	file.close();
	cout << "=======================================" << endl;
	cout << (status.language == Language::Russian ? "   Игра успешно загружена! Продолжаем... " : "   Game loaded successfully! Continuing... ") << endl;
	cout << "=======================================" << endl;
	Wait(status);
	StartGame(status);
}