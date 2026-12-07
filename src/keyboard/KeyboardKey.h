#pragma once
#include "../../vendor/Vendor.h"
#include "../game/Common.h"

class KeyboardKey {
public:
    char letter;
    RectangleShape box;
    static vector<KeyboardKey> keys;
    static void init();
    static void draw();

private:
    KeyboardKey(int value);
    Text text;
};