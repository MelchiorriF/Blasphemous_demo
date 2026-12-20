#pragma once

#include "config.hpp"
#include "assets.hpp"
#include "player.hpp"
#include "world.hpp"

///////////////
// GameState //
///////////////

struct GameState {
    Player player;
    World world;
    bool music_fading_in = true;
    float fade_in_elapsed = 0.f;
    float fade_in_duration = 3.f;
    bool focus = false;
    bool game_running = true;
    Assets& assets;

    GameState(Assets& assets);

    void pause_game();
    void reset_game();
    void update(float delta);
    void draw(sf::RenderTarget& target);
    void draw_UI(sf::RenderTarget& target);
};