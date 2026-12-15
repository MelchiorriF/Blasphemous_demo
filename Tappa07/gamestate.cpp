#include "gamestate.hpp"

///////////////
// GameState //
///////////////

GameState::GameState(Assets& assets) :
    player(assets),
    world(assets)
{
    assets.game_music.setLooping(true);
    assets.game_music.play();
}

void GameState::pause_game() {
    game_running = !game_running;
}

void GameState::reset_game() {
    player.reset();
}

void GameState::update(float delta) {
    if (!game_running) return;

    sf::Vector2f prev_pos = player.position;    // The position of the player in the previous frame (needed for collisions)

    player.move(delta);
    player.animate();
    
    world.animate();
    world.collisions(player, prev_pos);
}

void GameState::draw(sf::RenderWindow& window) {
    world.draw(window, player.position);
    player.draw(window);
}