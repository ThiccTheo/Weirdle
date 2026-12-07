#include "Resource.h"

Font Resource::comfortaa;
Texture Resource::tileTexture;
Texture Resource::lengthArrowsTexture;

void Resource::load() {
    comfortaa.loadFromFile("assets/comfortaa.ttf");
    tileTexture.loadFromFile("assets/tile_sheet.png");
    lengthArrowsTexture.loadFromFile("assets/length_arrows.png");
}