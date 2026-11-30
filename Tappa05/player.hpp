#pragma once

#include "config.hpp"
#include "assets.hpp"

////////////
// Player //
////////////

struct Player {
    sf::Vector2f position = player_starting_position;
    sf::FloatRect collision = {{position.x - 35, position.y}, {70, 4}};
    float velocity_y = 0;       // To handle jumps
    float speed = 350;          // Horizontal walking speed (in pixels per seconds)
    int direction = 1;          // 1 when facing right, -1 when facing left
    bool on_ground = true;
    bool on_platform = false;

    // Input hold booleans
    bool holding_left = false;
    bool holding_right = false;
    bool holding_jump = false;

    Assets& assets;
    Spritesheet* current_sheet = &assets.idle;
    sf::Clock animation_clock;

    Player(Assets& my_assets);
    
    void reset();
    void move(float delta);
    void start_jump();
    void manage_spritesheet(bool prev_plat);
    void animate();
    void draw(sf::RenderWindow& window);
};