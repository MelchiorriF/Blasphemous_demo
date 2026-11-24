#include "gamestate.hpp"

///////////////
// GameState //
///////////////

GameState::GameState(Assets& assets) :
    player(assets),
    background(assets),
    world(assets)
{}

void GameState::pause_game() {
    game_running = !game_running;
}

void GameState::reset_game() {
    player.reset();
}

void GameState::update(float delta) {
    if (!game_running) return;

    sf::Vector2f prev_pos = player.position;    // The position of the player in the previous frame (needed for collisions)
    bool prev_plat = player.on_platform;        // The on_platform value of the player in the previous frame (needed to detect falls)

    player.move(delta);
    player.manage_spritesheet(prev_plat);
    player.animate();

    collisions(prev_pos);
}

void GameState::collisions(sf::Vector2f prev_pos) {
    level_limits();
    
    player.on_platform = false;
    for (auto& p : world.platforms) {
        bool within_x = player.collision.position.x + player.collision.size.x >= p.position.x + 6 && player.collision.position.x <= p.position.x + p.size.x - 6;
        bool crossed_y = prev_pos.y <= p.position.y + 20 && player.position.y >= p.position.y + 20;
        if (within_x && crossed_y && player.velocity_y >= 0) {          // The collision happens only if the character is coming from above
            player.on_platform = true;
            player.position.y = p.position.y + 20;
            break;
        }
    }
}

void GameState::level_limits() {
    float sizex = player.current_sheet->frames[player.current_sheet->current_frame].size.x;
    if (player.position.x - sizex < 0)
        player.position.x = sizex;
    if (player.position.x + sizex > window_width)
        player.position.x = window_width - sizex;

    if (player.position.y > ground) {
        player.position.y = ground;
        player.on_ground = true;
    }
}

void GameState::draw(sf::RenderWindow& window) {
    //TODO background.draw(window);
    world.draw(window);
    player.draw(window);
}