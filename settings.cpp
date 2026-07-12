#include "game.h"
#include <fstream>
#include <iostream>

using namespace std;

void SaveSettings(GameStatus& status) {
    ofstream file("settings.txt");
    if (!file.is_open()) return;
    file << (int)status.speed << endl;
    file << (int)status.soundon << endl;
    file << (int)status.language << endl;
    file.close();
}

void LoadSettings(GameStatus& status) {
    ifstream file("settings.txt");
    if (!file.is_open()) {
        SaveSettings(status);
        return;
    }
    int speed, sound, lang;
    file >> speed >> sound >> lang;
    if (speed == 30) status.speed = GameSpeed::Slow;
    else if (speed == 20) status.speed = GameSpeed::Medium;
    else if (speed == 10) status.speed = GameSpeed::Fast;
    else status.speed = GameSpeed::Slow; // если что-то не так — ставим по умолчанию

    status.soundon = (sound == 1);
    status.language = (Language)lang;
    file.close();
}