#pragma once

#include "config.hpp"
#include "assets.hpp"

////////////
// Ending //
////////////

struct Ending {
    Assets& assets;

    // To show the victory screen
    bool victory = false;
    int best_time = TIMER*100;

    // To handle fading out
    float opacity = 0.f;
    bool fading_out = false;
    float fade_out_elapsed = 0.f;
    float fade_out_duration = 2.f;

    Ending(Assets& my_assets);

    void reset();
    void update(float delta);
    void draw(sf::RenderTarget& target);
};