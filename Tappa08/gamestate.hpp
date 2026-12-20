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
    Assets& assets;
    sf::Clock timer;

    // To handle updates
    bool focus = false;
    bool game_running = false;

    // To handle music
    bool music_fading_in = true;
    float fade_in_elapsed = 0.f;
    float fade_in_duration = 3.f;

    GameState(Assets& assets);

    void pause_game();
    void reset_game();
    void update(float delta);
    void draw(sf::RenderTarget& target);
    void draw_UI(sf::RenderTarget& target);
};