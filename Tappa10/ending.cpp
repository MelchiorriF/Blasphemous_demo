#include "ending.hpp"

////////////
// Ending //
////////////

Ending::Ending(Assets& assets) :
    assets(assets)
{}

void Ending::reset() {
    victory = false;
    opacity = 0.f;
    fading_out = true;
    fade_out_elapsed = 0.f;
}

void Ending::update(float delta) {
    // Slowly turn the screen black
    if (fading_out) {
        fade_out_elapsed += delta;
        opacity = 255.f*(fade_out_elapsed/fade_out_duration);
        if (fade_out_elapsed >= fade_out_duration) {
            opacity = 255.f;
            fading_out = false;
        }
    }
}

void Ending::draw(sf::RenderTarget& target) {
    // Save the view that is centered on the player
    sf::View canvas_view = target.getView();
    // Switch to window coordinates
    target.setView(target.getDefaultView());

    // Draw the black background
    sf::RectangleShape fade_rect({WINDOW_WIDTH, WINDOW_HEIGHT});
    fade_rect.setFillColor(sf::Color(0, 0, 0, opacity));
    target.draw(fade_rect);

    // Draw the message
    sf::Sprite message(victory ? assets.victory : assets.game_over);
    message.setScale({2.f, 2.f});
    message.setOrigin(static_cast<sf::Vector2f>(message.getLocalBounds().size)/2.f);
    message.setPosition({WINDOW_WIDTH/2, WINDOW_HEIGHT/2});
    message.setColor(sf::Color(255, 255, 255, opacity));
    target.draw(message);

    // Draw the play_again text
    sf::Text play_again{assets.font, "Press any key to play again", FONT_SIZE};
    sf::FloatRect bounds = play_again.getLocalBounds();
    play_again.setOrigin({bounds.position.x + bounds.size.x/2, bounds.position.y + bounds.size.y/2});
    play_again.setPosition({WINDOW_WIDTH/2, WINDOW_HEIGHT/2 + 275});
    play_again.setFillColor(sf::Color(255, 255, 255, opacity));
    target.draw(play_again);

    // Draw the time (if player won)
    if (victory) {
        // Format elapsed time in minutes, seconds and hundredths
        int minutes = best_time / 6000;
        int seconds = (best_time / 100) % 60;
        int hundredths = best_time % 100;

         // Lambda function to put leading zero
        auto pad = [](int x) {
            return (x < 10 ? "0" : "") + std::to_string(x);
        };

        sf::Text time{assets.font, "Best time\n" + pad(minutes) + " : " + pad(seconds) + " : " + pad(hundredths), FONT_SIZE};
        sf::FloatRect bounds = time.getLocalBounds();
        time.setOrigin({bounds.position.x + bounds.size.x/2, bounds.position.y + bounds.size.y/2});
        time.setPosition({WINDOW_WIDTH/2, WINDOW_HEIGHT/2 - 275});
        time.setFillColor(sf::Color(255, 255, 255, opacity));
        target.draw(time);
    }

    // Restore the view that is centered on the player
    target.setView(canvas_view);
}