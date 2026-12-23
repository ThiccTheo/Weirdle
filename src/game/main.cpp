#include "Game.h"
#include "../data/Data.h"
#include "../resource/Resource.h"

int main() {
    Resource::require(Data::init("assets/words.txt"), "assets/words.txt");
    Game::init();
    Resource::load();
    Game::run();
    return EXIT_SUCCESS;
}
