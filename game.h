#pragma once
#include <string>
#include <vector>

enum class Language {
	Russian = 0,
	English = 1
};

enum class GameSpeed : int {
	Slow = 30,
	Medium = 20,
	Fast = 10
};

struct Question {
	std::string textquestion;
	std::string textanswer;
	int points;
	std::string category;
	bool isanswered;
	int qindex;
	Question():points(0),isanswered(false), qindex(0){}
};
struct Player {
	std::string name;
	int score;
	int correctansweres;
	bool ishintused;
	Player(std::string playername="") :name(playername), score(0), correctansweres(0), ishintused(false) {}
};

struct Record {
	std::string name;
	int score;
	int correctanswers;
	std::string date;

	Record() :score(0), correctanswers(0) {}
	Record(const std::string& n, int s, int c, const std::string& d):
		name(n), score(s),correctanswers(c),date(d){ }
};

struct GameStatus {
	Player players[2];
	Question Board[5][5];
	int indexcurplayer;
	GameSpeed speed;
	bool soundon;
	Language language;
	std::vector<std::vector<Question>>questionBank;
	GameStatus():indexcurplayer(0),speed(GameSpeed::Slow),soundon(true),language(Language::Russian){
		questionBank.resize(5);
	}
};

typedef void(*MenuAction)(GameStatus& status);

void MainMenu(GameStatus& status);
void NewGame(GameStatus& status);
void LoadGame(GameStatus& status);
void SettingsMenu(GameStatus& status);
void ShowRecords(GameStatus& status);
void ExitGame(GameStatus& status);

void LoadQuestions(GameStatus& status);
void SaveGame(GameStatus& status);

void Wait(GameStatus& status);
int MoveCursor(int activeItem, int maxItem, int arrowkey);

void DisplayBoard(GameStatus& status);
void StartGame(GameStatus& status);
int SelectQuestion(GameStatus& status, int& row, int& col);
void EndGame(GameStatus& status);

std::string ProcessString(std::string s);
void ProcessQuestion(GameStatus& status, int row, int col);
bool CheckAnswer(std::string playerAnswer, std::string correctAnswer);
bool AnswerTimer(std::string &answer, GameStatus& status);

int PauseMenu(GameStatus& status);
void LoadSettings(GameStatus& status);
void SaveSettings(GameStatus& status);
void LoadRecords(std::vector<Record>& records);
void SaveRecords(const std::vector<Record>& records);
void AddRecord(GameStatus& status, const std::string& name, int score, int correct);
