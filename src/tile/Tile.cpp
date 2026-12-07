#include "Tile.h"
#include "../game/Game.h"
#include "../resource/Resource.h"
#include "../data/Data.h"
#include "../keyboard/Keyboard.h"

vector<Tile> Tile::v_tile;
const int Tile::size = 60;
string Tile::hiddenWord = "";
int Tile::currentX = 0;
int Tile::currentY = 0;
// FIX: removed keyDelay and keyCounter (the frame counter that made held keys repeat). Keys now go through Game::isKeyJustPressed().
char Tile::currentKey = ' ';
int Tile::guesses = 0;
string Tile::addedWord;

Tile::Tile(int x, int y) {
	sprite.setTexture(Resource::tileTexture);
	sprite.setTextureRect(IntRect(0, 0, 60, 60));
	x *= size;
	y *= size;
	sprite.setPosition(static_cast<float>(x + (Game::window.getSize().x / 2 - Game::wordLength * 30)), static_cast<float>(y));
	letter.setFont(Resource::comfortaa);
	letter.setFillColor(Color::Black);
	letter.setPosition(sprite.getPosition().x + 18.f, sprite.getPosition().y + 15.f);
	letter.setString("");
}

void Tile::init() {
	if (v_tile.size() > 0) {
		v_tile.clear();
	}
	currentX = 0;
	currentY = 0;
	hiddenWord = "";
	currentKey = ' ';
	guesses = 0;
	addedWord = "";

	for (int i = 0; i < Game::wordLength + 1; i++) {
		for (int j = 0; j < Game::wordLength; j++) {
			v_tile.push_back(Tile(j, i));
		}
	}
	hiddenWord = Data::words[Game::wordLength - 1][rand() % Data::words[Game::wordLength-1].size()];
}

void Tile::draw() {
	for (size_t i = 0; i < v_tile.size(); i++) {
		Game::window.draw(v_tile[i].sprite);
		Game::window.draw(v_tile[i].letter);
	}
}

//ASCII VALUE: A = 65, Z = 90
//Get letter and add 65 to find the char equivalent
void Tile::update() {
	// FIX: letters, Enter and Backspace use Game::isKeyJustPressed() so a held key counts once, and only while the window is focused.
	for (int i = Keyboard::A; i <= Keyboard::Z; i++) {
		if (Game::isKeyJustPressed(static_cast<Keyboard::Key>(i))) {
			currentKey = i + 65;
			if (currentX < Game::wordLength) {
				v_tile[currentX + (currentY * Game::wordLength)].letter.setString(currentKey);
				v_tile[currentX + (currentY * Game::wordLength)].index = i;
				currentX++;
			}
			break;
		}
	}

	/*if (keyCounter >= keyDelay && Keyboard::isKeyPressed(Keyboard::LBracket)) {
		cout << "\033[H\033[J";
		cout << hiddenWord << '\n';
		keyCounter = 0;
	}*/

	if (Game::isKeyJustPressed(Keyboard::Enter) && currentX >= Game::wordLength) {
		if (checkValidity()) {
			string hidden = hiddenWord;
			string input = addedWord;

			//greens
			for (int i = 0; i < Game::wordLength; i++) {
				if (input[i] == hidden[i]) {
					input[i] = '%';
					hidden[i] = '_';
				}
			}

			//yellow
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

			//coloring
			for (int i = 0; i < Game::wordLength; i++) {
				auto& tile = v_tile[i + (currentY * Game::wordLength)];
				if (input[i] == '%') {
					tile.sprite.setTextureRect(IntRect(180, 0, 60, 60));
					KEY::keyVector[tile.index].box.setFillColor(Color(106, 170, 100));
				}
				else if (input[i] == '&') {
					tile.sprite.setTextureRect(IntRect(120, 0, 60, 60));
					if (KEY::keyVector[tile.index].box.getFillColor() != Color(106, 170, 100)) {
						KEY::keyVector[tile.index].box.setFillColor(Color(201, 180, 104));
					}
				}
				else {
					tile.sprite.setTextureRect(IntRect(60, 0, 60, 60));
					if (KEY::keyVector[tile.index].box.getFillColor() != Color(106, 170, 100) && KEY::keyVector[tile.index].box.getFillColor() != Color(201, 180, 104)) {
						KEY::keyVector[tile.index].box.setFillColor(Color(120, 124, 126));
					}
				}
			}

			if (addedWord == hiddenWord) {
				Game::isWon = true;
			}

			if (currentY < Game::wordLength) {
				currentY++;
				currentX = 0;
				guesses++;
			}
			else {
				guesses++;
				if (addedWord == hiddenWord) {
					Game::isWon = true;
				}
				else if (addedWord != hiddenWord) {
					Game::isLost = true;
				}
			}
		}
		else {
			showError();
		}
	}

	if (Game::isKeyJustPressed(Keyboard::Backspace)) {
		if (currentX > Game::wordLength) {
			currentX = Game::wordLength;
		}
		if (currentX > 0) {
			currentX--;
		}
		v_tile[currentX + (currentY * Game::wordLength)].letter.setString(' ');
	}
}

bool Tile::checkValidity() {
	addedWord = "";
	for (int i = 0; i < Game::wordLength; i++) {
		addedWord += v_tile[i + (currentY * Game::wordLength)].letter.getString();
	}
	
	for (size_t i = 0; i < Data::words[Game::wordLength - 1].size(); i++) {
		if (addedWord == Data::words[Game::wordLength - 1][i]) {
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
			v_tile[i + (currentY * Game::wordLength)].sprite.setTextureRect(IntRect(240, 0, 60, 60));
		}
		draw();
		Game::window.display();
	}
	for (size_t i = 0; i < Game::wordLength; i++) {
		v_tile[i + (currentY * Game::wordLength)].sprite.setTextureRect(IntRect(0, 0, 60, 60));
	}
}