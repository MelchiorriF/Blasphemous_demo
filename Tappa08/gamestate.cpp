#include "gamestate.hpp"

///////////////
// GameState //
///////////////

GameState::GameState(Assets& assets) :
    player(assets),
    world(assets),
    assets(assets)
{
    // Play the music loop
    assets.game_music.setLooping(true);
    assets.game_music.setVolume(0);
    assets.game_music.play();
}

// Stop or resume updating
void GameState::pause_game() {
    game_running = !game_running;
}

// Start next try
void GameState::reset_game() {
    player.reset();
}

// Update the player and the world
void GameState::update(float delta) {
    if (!game_running) return;

    // Save the position of the player in the previous frame (needed for collisions)
    sf::Vector2f prev_pos = player.position;

    player.move(delta);
    player.animate();
    
    world.animate();
    world.collisions(player, prev_pos);

    // Slowly rise music volume
    if (music_fading_in) {
        fade_in_elapsed += delta;
        assets.game_music.setVolume(100*fade_in_elapsed/fade_in_duration);
        if (fade_in_elapsed >= fade_in_duration) {
            assets.game_music.setVolume(100);
            music_fading_in = false;
        }
    }
}

// Draw the player and the world (on the canvas)
void GameState::draw(sf::RenderTarget& target) {
    world.draw(target, player.position);
    player.draw(target);
    draw_UI(target);
}

// Draw the UI
void GameState::draw_UI(sf::RenderTarget& target) {
    sf::View canvas_view = target.getView();    // Save the view that is centered on the player
    target.setView(target.getDefaultView());    // Switch to window coordinates

    // Draw the timer in the upper left corner
    sf::Sprite sprite(assets.timer_background);
    sprite.setScale({2.f, 2.f});
    sprite.setPosition(TIMER_POSITION);
    target.draw(sprite);

    target.setView(canvas_view);    // Restore the view that is centered on the player
}