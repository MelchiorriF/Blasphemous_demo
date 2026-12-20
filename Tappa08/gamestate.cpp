#include "gamestate.hpp"

///////////////
// GameState //
///////////////

GameState::GameState(Assets& assets) :
    player(assets),
    world(assets),
    assets(assets)
{
    assets.game_music.setLooping(true);
    assets.game_music.setVolume(0);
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

    if (music_fading_in) {
        fade_in_elapsed += delta;
        assets.game_music.setVolume(100*fade_in_elapsed/fade_in_duration);
        if (fade_in_elapsed >= fade_in_duration) {
            assets.game_music.setVolume(100);
            music_fading_in = false;
        }
    }
}

void GameState::draw(sf::RenderTarget& target) {
    world.draw(target, player.position);
    player.draw(target);
    draw_UI(target);
}

void GameState::draw_UI(sf::RenderTarget& target) {
    sf::View game_view = target.getView();      // Save the view that is centered on the player
    target.setView(target.getDefaultView());    // Switch to window coordinates (with viewport)

    sf::Sprite sprite(assets.timer_background);
    sprite.setScale({2.f, 2.f});
    sprite.setPosition(timer_position);
    target.draw(sprite);

    target.setView(game_view);  // Restore the canvas view for next iteration
}