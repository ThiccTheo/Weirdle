// windows.h comes first so its names don't clash with the "using namespace" lines in the other headers.
#ifdef _WIN32
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif
#include "Resource.h"
#include <cstdlib>

Font Resource::comfortaa;
Texture Resource::tileTexture;
Texture Resource::lengthArrowsTexture;

void Resource::load() {
    require(comfortaa.loadFromFile("assets/comfortaa.ttf"), "assets/comfortaa.ttf");
    require(tileTexture.loadFromFile("assets/tile_sheet.png"), "assets/tile_sheet.png");
    require(lengthArrowsTexture.loadFromFile("assets/length_arrows.png"), "assets/length_arrows.png");
}

// FIX: added. Stops with an error message if a file in assets/ didn't load. Before, the game closed or drew nothing
// without saying why. This isn't assert() because Release builds strip assert() out.
void Resource::require(bool isLoaded, const string& path) {
    if (isLoaded) {
        return;
    }
    string message = "Could not load " + path + ".\n\nKeep the assets folder next to Weirdle.exe.";
#ifdef _WIN32
    MessageBoxA(NULL, message.c_str(), "Weirdle", MB_OK | MB_ICONERROR);
#else
    cerr << message << '\n';
#endif
    exit(EXIT_FAILURE);
}
