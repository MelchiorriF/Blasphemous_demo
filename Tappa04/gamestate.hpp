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
    Background background;
    World world;
    bool focus = false;
    bool game_running = true;

    GameState(Assets& assets);

    void pause_game();
    void reset_game();
    void update(float delta);
    void collisions(sf::Vector2f prev_pos);
    void level_limits();
    void draw(sf::RenderWindow& window);
};