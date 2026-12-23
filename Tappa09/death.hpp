#pragma once

#include "config.hpp"
#include "assets.hpp"

///////////
// Death //
///////////

struct Death {
    Assets& assets;

    // To handle fading out
    float opacity = 0.f;
    bool fading_out = false;
    float fade_out_elapsed = 0.f;
    float fade_out_duration = 2.f;

    Death(Assets& my_assets);

    void reset();
    void update(float delta);
    void draw(sf::RenderTarget& target);
};