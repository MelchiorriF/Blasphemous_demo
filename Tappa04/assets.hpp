#pragma once

#include "config.hpp"
#include "spritesheet.hpp"

////////////
// Assets //
////////////

struct Assets {
    sf::Texture background;
    sf::Texture tileset;
    sf::Image layer1;
    sf::Image layer2;

    Spritesheet idle;
    Spritesheet walking;
    Spritesheet jumping;
    Spritesheet falling;

    Assets();
};