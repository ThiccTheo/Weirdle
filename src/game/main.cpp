#include "Game.h"
#include "../data/Data.h"
#include "../resource/Resource.h"

int main() {
    if (Data::init("assets/words.txt")) {
        Game::init();
        Resource::load();
        Game::run();
    }
    return EXIT_SUCCESS;
}