#include "menu.hpp"

//////////
// Menu //
//////////

Menu::Menu(Assets& assets) :
    assets(assets)
{}

void Menu::update(float delta) {
    if (animation_clock.getElapsedTime().asSeconds() > 0.5) {
        if (rising) height_offset += 4;
        else height_offset -= 4;
        if (height_offset <= 0 || height_offset >= 16) rising = !rising;
        animation_clock.restart();
    }
}

void Menu::draw(sf::RenderTarget& target) {//TODO expand the main menu
    // Save the view that is centered on the player
    sf::View canvas_view = target.getView();
    // Switch to window coordinates
    target.setView(target.getDefaultView());

    // Draw the title
    sf::Sprite title(assets.title);
    title.setScale({2.f, 2.f});
    title.setOrigin(static_cast<sf::Vector2f>(assets.title.getSize())/2.f);
    title.setPosition({WINDOW_WIDTH/2, WINDOW_HEIGHT/2 - height_offset});
    target.draw(title);

    // Draw the press_any_key text
    sf::Text press_any_key{assets.font, "Press any key to start", FONT_SIZE};
    sf::FloatRect bounds = press_any_key.getLocalBounds();
    press_any_key.setOrigin({bounds.position.x + bounds.size.x/2, bounds.position.y + bounds.size.y/2});
    press_any_key.setPosition({WINDOW_WIDTH/2, WINDOW_HEIGHT/2 + 200});
    target.draw(press_any_key);

    // Restore the view that is centered on the player
    target.setView(canvas_view);
}