#pragma once
#include "../../vendor/Vendor.h"
#include "../game/Common.h"

class Resource {
public:
    static Font comfortaa;
    static void load();
    static void require(bool isLoaded, const string& path);
    static Texture tileTexture;
    static Texture lengthArrowsTexture;

private:
};