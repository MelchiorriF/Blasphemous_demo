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
    timer.reset();
}

// Stop or resume updating
void GameState::pause_game() {
    if (game_running) timer.stop();
    else timer.start();
    game_running = !game_running;
}

// Start next try
void GameState::reset_game() {
    player.reset();
    timer.reset();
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

    // Stop the timer when the player cannot move
    if (player.locked_animation) timer.stop();
    else timer.start();
}

// Draw the player and the world (on the canvas)
void GameState::draw(sf::RenderTarget& target) {
    world.draw(target, player.position);
    player.draw(target);
    draw_UI(target);
}

// Draw the UI
void GameState::draw_UI(sf::RenderTarget& target) {
    // Save the view that is centered on the player
    sf::View canvas_view = target.getView();
    // Switch to window coordinates
    target.setView(target.getDefaultView());

    // Draw the timer background in the upper left corner
    sf::Sprite sprite(assets.timer_background);
    sprite.setScale({2.f, 2.f});
    sprite.setPosition(TIMER_POSITION);
    target.draw(sprite);

    // Compute elapsed and remaining time (in hundredths of seconds)
    int elapsed = timer.getElapsedTime().asMilliseconds()/10;
    int remaining = std::max(0, (TIMER * 100) - elapsed);

    if (remaining == 0) reset_game();

    // Format remaining time in minutes, seconds and hundredths
    int minutes = remaining / 6000;
    int seconds = (remaining / 100) % 60;
    int hundredths = remaining % 100;

    // Lambda function to put leading zero
    auto pad = [](int x) {
        return (x < 10 ? "0" : "") + std::to_string(x);
    };

    // Draw the time left
    std::string text = pad(minutes) + " : " + pad(seconds) + " : " + pad(hundredths);
    sf::Text time_left{assets.font, text, FONT_SIZE};
    if (elapsed > 0) time_left.setFillColor(sf::Color(223, 180, 0));
    time_left.setPosition(TIME_LEFT_POSITION);
    target.draw(time_left);

    // Restore the view that is centered on the player
    target.setView(canvas_view);
}