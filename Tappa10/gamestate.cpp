#include "gamestate.hpp"

///////////////
// GameState //
///////////////

GameState::GameState(Assets& assets) :
    menu(assets),
    ending(assets),
    player(assets),
    world(assets),
    assets(assets)
{
    assets.game_music.setVolume(0);
    timer.reset();
}

// Change scene, play the music loop and prepare the clock
void GameState::start_game() {
    current_scene = Scene::Gameplay;
    assets.game_music.play();
    assets.spawn_sound.play();
    music_fading_in = true;
}

// Start next try
void GameState::reset_game() {
    current_scene = Scene::Gameplay;
    assets.spawn_sound.play();
    ending.reset();
    player.reset();
    world.reset();
    timer.reset();
}

// Stop or resume the timer
void GameState::pause_game(bool has_focus) {
    focus = has_focus;

    if (current_scene == Scene::Gameplay) {
        if (focus) timer.start();
        else timer.stop();
    }
}

// Update the player and the world
void GameState::update(float delta) {
    if (!focus) return;

    // Check if the player died from the last update
    if (player.state == 1) {
        current_scene = Scene::Finish;
        ending.fading_out = true;
        assets.game_over_sound.play();
    }

    // Check if the player won from the last update
    if (player.state == 2) {
        current_scene = Scene::Finish;
        ending.victory = true;
        ending.best_time = std::min(ending.best_time, timer.getElapsedTime().asMilliseconds()/10);
        ending.fading_out = true;
        assets.victory_sound.play();
    }
    
    // Route the update to the menu or the deathscreen
    if (current_scene == Scene::Start) {
        menu.update(delta);
        return;
    }
    if (current_scene == Scene::Finish) {
        ending.update(delta);
        return;
    }

    // Save the position of the player in the previous frame (needed for collisions)
    sf::Vector2f prev_pos = player.position;

    player.move(delta);
    player.animate();
    
    world.animate();
    world.collisions(player, prev_pos);

    // Slowly rise music volume
    if (music_fading_in) {
        fade_in_elapsed += delta;
        assets.game_music.setVolume(100*(fade_in_elapsed/fade_in_duration));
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
    // Route the draw to the menu if not in actual gameplay
    if (current_scene == Scene::Start) {
        menu.draw(target);
        return;
    }
    
    world.draw(target, player.position);
    player.draw(target);
    draw_UI(target);

    // Draw the death screen over the scene
    if (current_scene == Scene::Finish) ending.draw(target);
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
    sprite.setPosition(timer_position);
    target.draw(sprite);

    // Compute elapsed and remaining time (in hundredths of seconds)
    int elapsed = timer.getElapsedTime().asMilliseconds()/10;
    int remaining = std::max(0, TIMER*100 - elapsed);

    if (remaining <= 0) player.state = 1;

    // Format remaining time in minutes, seconds and hundredths
    int minutes = remaining / 6000;
    int seconds = (remaining / 100) % 60;
    int hundredths = remaining % 100;

    // Lambda function to put leading zero
    auto pad = [](int x) {
        return (x < 10 ? "0" : "") + std::to_string(x);
    };

    // Draw the time in the corner
    std::string text = pad(minutes) + " : " + pad(seconds) + " : " + pad(hundredths);
    sf::Text time_left{assets.font, text, FONT_SIZE};
    if (elapsed > 0) time_left.setFillColor(sf::Color(223, 180, 0));
    time_left.setPosition(time_left_position);
    target.draw(time_left);

    // Restore the view that is centered on the player
    target.setView(canvas_view);
}