#pragma once

#include "config.hpp"
#include "assets.hpp"

////////////////
// PlayerStet //
////////////////

enum class PlayerState {
    Alive,
    Dead,
    Vicorious
};

////////////
// Player //
////////////

struct Player {
    Assets& assets;
    Spritesheet* current_sheet = &assets.respawn;
    sf::Clock animation_clock;

    // Position and position-related boxes
    sf::Vector2f position = PLAYER_STARTING_POS;
    sf::FloatRect collision = {{position.x - 35, position.y}, {70, 4}};
    sf::FloatRect hitbox = {{position.x-10, position.y-120},{155, 100}};

    int direction = 1;  // 1 when facing right, -1 when facing left

    // Input booleans
    bool holding_left = false;
    bool holding_right = false;
    bool holding_jump = false;
    bool holding_attack = false;

    // To handle jumps
    float velocity_y = 0;
    bool on_ground = true;

    // To handle step sounds
    int step_index = 0;
    int step_sound = 0;

    // Check variables
    PlayerState player_state = PlayerState::Alive;
    bool can_hit = true;
    bool can_attack = true;
    bool locked_animation = true;

    Player(Assets& my_assets);
    
    void reset();
    void move(float delta);
    void start_jump();
    void start_attack();
    void die();
    void win();
    void animate();
    void draw(sf::RenderTarget& target);
};