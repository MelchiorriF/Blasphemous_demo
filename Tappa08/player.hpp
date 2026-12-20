#pragma once

#include "config.hpp"
#include "assets.hpp"

////////////
// Player //
////////////

struct Player {
    sf::Vector2f position = player_starting_position;
    sf::FloatRect collision = {{position.x - 35, position.y}, {70, 4}};
    sf::FloatRect hitbox = {{position.x-10, position.y-120},{155, 100}};
    float velocity_y = 0;       // To handle jumps
    float speed = 350;          // Horizontal walking speed (in pixels per seconds)
    int direction = 1;          // 1 when facing right, -1 when facing left

    bool on_ground = true;
    bool on_platform = false;

    int step_index = 0;
    bool step_sound = true;

    // Input booleans
    bool holding_left = false;
    bool holding_right = false;
    bool holding_jump = false;
    bool holding_attack = false;
    bool can_attack = true;
    bool locked_animation = true;

    Assets& assets;
    Spritesheet* current_sheet = &assets.respawn;
    sf::Clock animation_clock;

    Player(Assets& my_assets);
    
    void reset();
    void move(float delta);
    void start_jump();
    void start_attack();
    void die();
    void animate();
    void draw(sf::RenderTarget& target);
};