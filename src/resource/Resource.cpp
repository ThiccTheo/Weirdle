#include "Resource.h"

Font Resource::comfortaa;
Texture Resource::tileTexture;
Texture Resource::lengthArrowsTexture;

void Resource::load() {
    comfortaa.loadFromFile("src/resource/comfortaa.ttf");
    tileTexture.loadFromFile("src/resource/tile_sheet.png");
    lengthArrowsTexture.loadFromFile("src/resource/length_arrows.png");
}