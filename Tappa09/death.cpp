#include "death.hpp"

///////////
// Death //
///////////

Death::Death(Assets& assets) :
    assets(assets)
{}

void Death::reset() {
    opacity = 0.f;
    fading_out = true;
    fade_out_elapsed = 0.f;
}

void Death::update(float delta) {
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

void Death::draw(sf::RenderTarget& target) {
    // Save the view that is centered on the player
    sf::View canvas_view = target.getView();
    // Switch to window coordinates
    target.setView(target.getDefaultView());

    // Draw the black background
    sf::RectangleShape fade_rect({WINDOW_WIDTH, WINDOW_HEIGHT});
    fade_rect.setFillColor(sf::Color(0, 0, 0, opacity));
    target.draw(fade_rect);

    // Draw the game over
    sf::Sprite game_over(assets.game_over);
    game_over.setScale({2.f, 2.f});
    game_over.setOrigin(static_cast<sf::Vector2f>(assets.game_over.getSize())/2.f);
    game_over.setPosition({WINDOW_WIDTH/2, WINDOW_HEIGHT/2});
    game_over.setColor(sf::Color(255, 255, 255, opacity));
    target.draw(game_over);

    // Draw the try_again text
    sf::Text try_again{assets.font, "Press any key to try again", FONT_SIZE};
    sf::FloatRect bounds = try_again.getLocalBounds();
    try_again.setOrigin({bounds.position.x + bounds.size.x/2, bounds.position.y + bounds.size.y/2});
    try_again.setPosition({WINDOW_WIDTH/2, WINDOW_HEIGHT/2 + 275});
    try_again.setFillColor(sf::Color(255, 255, 255, opacity));
    target.draw(try_again);

    // Restore the view that is centered on the player
    target.setView(canvas_view);
}