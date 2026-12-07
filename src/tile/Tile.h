#pragma once
#include "../../vendor/Vendor.h"
#include "../game/Common.h"

class Tile {
public:
    static void init();
    static void draw();
    static void update();
    static const int SIZE;
    static int guessCount;
    static string hiddenWord;

private:
    int letterIndex;
    Sprite sprite;
    Text letter;
    static vector<Tile> tiles;
    static int currentRow;
    static int currentColumn;
    static char currentKey;
    static bool isGuessInWordList();
    Tile(int x, int y);
    static string currentGuess;
    static void showError();
};