#include "KeyboardKey.h"
#include "../resource/Resource.h"
#include "../game/Game.h"

vector<KeyboardKey> KeyboardKey::keys;

KeyboardKey::KeyboardKey(int value) {
    letter = value + 65;
    text.setFont(Resource::comfortaa);
    text.setString(letter);
    text.setFillColor(Color::Black);
    text.setCharacterSize(25);
    box.setSize(Vector2f(30.f, 30.f));
    box.setOutlineColor(Color::Black);
    box.setOutlineThickness(2.f);
    box.setFillColor(Color::White);
}
// ASCII VALUE: A = 65, Z = 90
// Get letter and add 65 to find the char equivalent

void KeyboardKey::init() {
    if (keys.size() > 0) {
        keys.clear();
    }
    for (int i = 0; i <= 25; i++) {
        keys.push_back(i);
        if (i < 13) {
            keys[i].box.setPosition(static_cast<float>(Game::window.getSize().x / 2.f - 260.f + (i * 40)),
                                    Game::window.getSize().y - 100.f);
        } else {
            keys[i].box.setPosition(static_cast<float>(Game::window.getSize().x / 2.f - 260.f + ((i - 13) * 40.f)),
                                    Game::window.getSize().y - 50.f);
        }
        keys[i].text.setPosition(keys[i].box.getPosition().x + 5.f, keys[i].box.getPosition().y);
    }
}

void KeyboardKey::draw() {
    for (size_t i = 0; i < keys.size(); i++) {
        Game::window.draw(keys[i].box);
        Game::window.draw(keys[i].text);
    }
}