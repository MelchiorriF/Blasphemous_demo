#include "menu.hpp"

//////////
// Menu //
//////////

Menu::Menu(Assets& assets) :
    assets(assets)
{}

void Menu::update(float delta) {
    //TODO complete
    return;
}

void Menu::draw(sf::RenderTarget& target) {
    // Save the view that is centered on the player
    sf::View canvas_view = target.getView();
    // Switch to window coordinates
    target.setView(target.getDefaultView());

    // Draw the title
    sf::Sprite sprite(assets.title);
    sprite.setScale({2.f, 2.f});
    sprite.setOrigin(static_cast<sf::Vector2f>(assets.title.getSize())/2.f);
    sprite.setPosition({WINDOW_WIDTH/2, WINDOW_HEIGHT/2});
    target.draw(sprite);

    // Draw the press_any_key text
    sf::Text press_any_key{assets.font, "Press any key to start", FONT_SIZE};
    sf::FloatRect bounds = press_any_key.getLocalBounds();
    press_any_key.setOrigin({bounds.position.x + bounds.size.x/2, bounds.position.y + bounds.size.y/2});
    press_any_key.setPosition({WINDOW_WIDTH/2, sprite.getPosition().y+180});
    target.draw(press_any_key);

    // Restore the view that is centered on the player
    target.setView(canvas_view);
}