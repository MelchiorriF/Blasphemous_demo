#pragma once

#include "config.hpp"
#include "spritesheet.hpp"

////////////
// Assets //
////////////

struct Assets {
    sf::Texture tileset;
    sf::Texture vortex;
    sf::Image layer1;
    sf::Image layer2;

    Spritesheet idle;
    Spritesheet walking;
    Spritesheet jumping;
    Spritesheet falling;
    Spritesheet attack;
    Spritesheet death;

    Assets();
};