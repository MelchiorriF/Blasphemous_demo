#pragma once

#include "config.hpp"
#include "assets.hpp"

//////////
// Menu //
//////////

struct Menu {
    Assets& assets;

    // To make the title move
    bool rising = true;
    float height_offset = 0;
    sf::Clock animation_clock;

    Menu(Assets& my_assets);

    void update(float delta);
    void draw(sf::RenderTarget& target);
};