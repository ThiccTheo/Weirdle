#include "Tile.h"
#include "../game/Game.h"
#include "../resource/Resource.h"
#include "../data/Data.h"
#include "../keyboard/KeyboardKey.h"
#include <random>

vector<Tile> Tile::tiles;
const int Tile::SIZE = 60;
string Tile::hiddenWord = "";
int Tile::currentColumn = 0;
int Tile::currentRow = 0;
// FIX: removed keyDelay and keyCounter (the frame counter that made held keys repeat). Keys now go through
// Game::isKeyJustPressed().
char Tile::currentKey = ' ';
int Tile::guessCount = 0;
string Tile::currentGuess;

Tile::Tile(int x, int y) {
    sprite.setTexture(Resource::tileTexture);
    sprite.setTextureRect(IntRect(0, 0, 60, 60));
    x *= SIZE;
    y *= SIZE;
    sprite.setPosition(static_cast<float>(x + (Game::window.getSize().x / 2 - Game::wordLength * 30)),
                       static_cast<float>(y));
    letter.setFont(Resource::comfortaa);
    letter.setFillColor(Color::Black);
    letter.setPosition(sprite.getPosition().x + 18.f, sprite.getPosition().y + 15.f);
    letter.setString("");
}

void Tile::init() {
    if (tiles.size() > 0) {
        tiles.clear();
    }
    currentColumn = 0;
    currentRow = 0;
    hiddenWord = "";
    currentKey = ' ';
    guessCount = 0;
    currentGuess = "";

    for (int i = 0; i < Game::wordLength + 1; i++) {
        for (int j = 0; j < Game::wordLength; j++) {
            tiles.push_back(Tile(j, i));
        }
    }
    // FIX: was rand() % size. rand() stops at 32,767 on Windows, so words past that point were never picked and some
    // others came up more often. This gives every word of the chosen length the same chance.
    static mt19937 generator(random_device{}());
    const vector<string>& candidates = Data::words[Game::wordLength - 1];
    uniform_int_distribution<size_t> pickIndex(0, candidates.size() - 1);
    hiddenWord = candidates[pickIndex(generator)];
}

void Tile::draw() {
    for (size_t i = 0; i < tiles.size(); i++) {
        Game::window.draw(tiles[i].sprite);
        Game::window.draw(tiles[i].letter);
    }
}

// ASCII VALUE: A = 65, Z = 90
// Get letter and add 65 to find the char equivalent
void Tile::update() {
    // FIX: letters, Enter and Backspace use Game::isKeyJustPressed() so a held key counts once, and only while the
    // window is focused.
    for (int i = Keyboard::A; i <= Keyboard::Z; i++) {
        if (Game::isKeyJustPressed(static_cast<Keyboard::Key>(i))) {
            currentKey = i + 65;
            if (currentColumn < Game::wordLength) {
                tiles[currentColumn + (currentRow * Game::wordLength)].letter.setString(currentKey);
                tiles[currentColumn + (currentRow * Game::wordLength)].letterIndex = i;
                currentColumn++;
            }
            break;
        }
    }

    /*if (keyCounter >= keyDelay && Keyboard::isKeyPressed(Keyboard::LBracket)) {
            cout << "\033[H\033[J";
            cout << hiddenWord << '\n';
            keyCounter = 0;
    }*/

    if (Game::isKeyJustPressed(Keyboard::Enter) && currentColumn >= Game::wordLength) {
        if (isGuessInWordList()) {
            string hidden = hiddenWord;
            string input = currentGuess;

            // greens
            for (int i = 0; i < Game::wordLength; i++) {
                if (input[i] == hidden[i]) {
                    input[i] = '%';
                    hidden[i] = '_';
                }
            }

            // yellow
            for (int i = 0; i < Game::wordLength; i++) {
                if (input[i] != '%') {
                    for (int j = 0; j < Game::wordLength; j++) {
                        if (input[i] == hidden[j]) {
                            input[i] = '&';
                            hidden[j] = '_';
                            break;
                        }
                    }
                }
            }

            // coloring
            for (int i = 0; i < Game::wordLength; i++) {
                auto& tile = tiles[i + (currentRow * Game::wordLength)];
                if (input[i] == '%') {
                    tile.sprite.setTextureRect(IntRect(180, 0, 60, 60));
                    KeyboardKey::keys[tile.letterIndex].box.setFillColor(Color(106, 170, 100));
                } else if (input[i] == '&') {
                    tile.sprite.setTextureRect(IntRect(120, 0, 60, 60));
                    if (KeyboardKey::keys[tile.letterIndex].box.getFillColor() != Color(106, 170, 100)) {
                        KeyboardKey::keys[tile.letterIndex].box.setFillColor(Color(201, 180, 104));
                    }
                } else {
                    tile.sprite.setTextureRect(IntRect(60, 0, 60, 60));
                    if (KeyboardKey::keys[tile.letterIndex].box.getFillColor() != Color(106, 170, 100) &&
                        KeyboardKey::keys[tile.letterIndex].box.getFillColor() != Color(201, 180, 104)) {
                        KeyboardKey::keys[tile.letterIndex].box.setFillColor(Color(120, 124, 126));
                    }
                }
            }

            if (currentGuess == hiddenWord) {
                Game::isWon = true;
            }

            if (currentRow < Game::wordLength) {
                currentRow++;
                currentColumn = 0;
                guessCount++;
            } else {
                guessCount++;
                if (currentGuess == hiddenWord) {
                    Game::isWon = true;
                } else if (currentGuess != hiddenWord) {
                    Game::isLost = true;
                }
            }
        } else {
            showError();
        }
    }

    if (Game::isKeyJustPressed(Keyboard::Backspace)) {
        if (currentColumn > Game::wordLength) {
            currentColumn = Game::wordLength;
        }
        if (currentColumn > 0) {
            currentColumn--;
        }
        tiles[currentColumn + (currentRow * Game::wordLength)].letter.setString(' ');
    }
}

bool Tile::isGuessInWordList() {
    currentGuess = "";
    for (int i = 0; i < Game::wordLength; i++) {
        currentGuess += tiles[i + (currentRow * Game::wordLength)].letter.getString();
    }

    for (size_t i = 0; i < Data::words[Game::wordLength - 1].size(); i++) {
        if (currentGuess == Data::words[Game::wordLength - 1][i]) {
            return true;
        }
    }
    return false;
}

void Tile::showError() {
    // FIX: Backspace only counts while the window is focused, and the loop ends if the window is closed.
    while (!(Keyboard::isKeyPressed(Keyboard::Backspace) && Game::window.hasFocus()) && Game::window.isOpen()) {
        // FIX: handle window events so Windows doesn't mark the game "Not Responding" and the close button works.
        Event event;
        while (Game::window.pollEvent(event)) {
            if (event.type == Event::Closed) {
                Game::window.close();
            }
        }
        for (size_t i = 0; i < Game::wordLength; i++) {
            tiles[i + (currentRow * Game::wordLength)].sprite.setTextureRect(IntRect(240, 0, 60, 60));
        }
        draw();
        Game::window.display();
    }
    for (size_t i = 0; i < Game::wordLength; i++) {
        tiles[i + (currentRow * Game::wordLength)].sprite.setTextureRect(IntRect(0, 0, 60, 60));
    }
}