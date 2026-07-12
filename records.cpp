#include "game.h"
#include <fstream>
#include <ctime>
#include <algorithm>
#include <iostream>

using namespace std;

void LoadRecords(vector<Record>& records) {
    ifstream file("records.txt");
    records.clear();
    if (!file.is_open()) return;
    string name, date;
    int score, correct;
    while (getline(file, name, '|')) {
        file >> score;
        file.ignore();
        file >> correct;
        file.ignore();
        getline(file, date);
        records.push_back({ name, score, correct, date });
    }
    file.close();
}

void SaveRecords(const vector<Record>& records) {
    ofstream file("records.txt");
    if (!file.is_open()) return;
    for (const auto& r : records) {
        file << r.name << "|" << r.score << "|" << r.correctanswers << "|" << r.date << endl;
    }
    file.close();
}

void AddRecord(GameStatus& status, const string& name, int score, int correct) {
    vector<Record> records;
    LoadRecords(records);

    time_t now = time(nullptr);
    tm ltime;
    localtime_s(&ltime, &now);
    char date[12];
    strftime(date, 12, "%d.%m.%Y", &ltime);

    records.push_back(Record{ name, score, correct, string(date) });

    sort(records.begin(), records.end(), [](const Record& a, const Record& b) {
        return a.score > b.score;
        });

    if (records.size() > 3) records.resize(3);
    SaveRecords(records);
}

void ShowRecords(GameStatus& status) {
    system("cls");
    vector<Record> records;
    LoadRecords(records);

    bool isRu = (status.language == Language::Russian);

    cout << "=======================================" << endl;
    cout << (isRu ? "       ËÓ×ØÈÅ ÐÅÇÓËÜÒÀÒÛ         " : "         TOP SCORES               ") << endl;
    cout << "=======================================" << endl;

    if (records.empty()) {
        cout << (isRu ? "   Ïîêà íåò ðåêîðäîâ :(" : "   No records yet :(") << endl;
    }
    else {
        cout << (isRu ? " Ìåñòî | Èãðîê         | Î÷êè | Ïðàâèëüíûõ | Äàòà" :
            " Place | Player         | Score| Correct    | Date") << endl;
        cout << "---------------------------------------" << endl;
        for (int i = 0; i < (int)records.size(); i++) {
            cout << "  " << i + 1 << "   | ";
            cout.width(14); cout << left << records[i].name;
            cout << "| " << records[i].score;
            cout << "   | " << records[i].correctanswers;
            cout << "        | " << records[i].date << endl;
        }
    }
    cout << "=======================================" << endl;
    Wait(status);
}