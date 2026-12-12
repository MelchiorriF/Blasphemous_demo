#include "config.hpp"
#include "assets.hpp"
#include "gamestate.hpp"

////////////
// Events //
////////////

// Close the window
void handle_close (sf::RenderWindow& window) {
    window.close();
}

// Constrain aspect ratio and map always the same portion of the world
void handle_resize (const sf::Event::Resized& resized, sf::View& view) {
    float aspect = static_cast<float>(window_width)/static_cast<float>(window_height);
    sf::Vector2u ws = resized.size;
    float new_aspect = static_cast<float>(ws.x)/static_cast<float>(ws.y);

    float viewport_width = 1.f;     // Percentage of the window width taken by the game horizontally
    float viewport_height = 1.f;    // Percentage of the window height taken by the game vertially
    float viewport_x = 0.f;         // Size of the left & right black bars
    float viewport_y = 0.f;         // Size of the top & bottom black bars

    if (new_aspect < aspect) {      // If now less wide with same height or higher with same width
        viewport_height = new_aspect/aspect;
        viewport_y = (1.f - viewport_height)/2.f;
    }
    else {                          // If now less high with same width or wider with same height
        viewport_width = aspect/new_aspect;
        viewport_x = (1.f - viewport_width)/2.f;
    }

    view.setViewport(sf::FloatRect({viewport_x, viewport_y}, {viewport_width, viewport_height}));
}

// Gain focus
void handle (const sf::Event::FocusGained&, GameState& state) {
    state.focus = true;
}

// Lose focus
void handle (const sf::Event::FocusLost&, GameState& state) {
    state.focus = false;
}

// Keyboard input press handle
void handle (const sf::Event::KeyPressed& key, GameState& state) {
    if (!state.focus)
        return;

    switch (key.scancode) {
    case sf::Keyboard::Scancode::Escape:
        state.pause_game();
        break;
    case sf::Keyboard::Scancode::R:
        state.reset_game();
        break;
    case sf::Keyboard::Scancode::K:
        state.player.start_attack();
        break;
    case sf::Keyboard::Scancode::A:
        state.player.holding_left = true;
        break;
    case sf::Keyboard::Scancode::D:
        state.player.holding_right = true;
        break;
    case sf::Keyboard::Scancode::Space:
        state.player.holding_jump = true;
        break;
    default:
        return;
    }
}

// Keyboard input release handle
void handle (const sf::Event::KeyReleased& key, GameState& state) {
    if (!state.focus)
        return;

    switch (key.scancode) {
    case sf::Keyboard::Scancode::Space:
        state.player.holding_jump = false;
        break;
    case sf::Keyboard::Scancode::A:
        state.player.holding_left = false;
        break;
    case sf::Keyboard::Scancode::D:
        state.player.holding_right = false;
        break;
    default:
        return;
    }
}

// Generic handle
template <typename T>
void handle (T& event, GameState& state) {}

///////////////
// Auxiliary //
///////////////

float round(float x) {
    return static_cast<int>(x+0.5);
}

//////////
// Main //
//////////

int main() {
    // Create the window
    sf::RenderWindow window(sf::VideoMode ({window_width, window_height}), window_title);
    window.setFramerateLimit(60);
    window.setMinimumSize(window.getSize());
    
    // Center the window
    sf::VideoMode desktopMode = sf::VideoMode::getDesktopMode();
    window.setPosition({(static_cast<int>(desktopMode.size.x) - window_width)/2, (static_cast<int>(desktopMode.size.y) - window_height)/2});

    // Gamestate loads assets
    Assets assets;
    GameState state(assets);

    // Clock and view
    sf::Clock game_clock;
    sf::View view = window.getDefaultView();

    // Main loop
    while (window.isOpen()) {
        window.handleEvents (
                            [&window](const sf::Event::Closed&) { handle_close(window); },
                            [&view](const sf::Event::Resized& event) { handle_resize(event, view); },
                            [&state] (const auto& event) { handle(event, state); }
        );

        // Move view (to integer values)
        view.setCenter({round(state.player.position.x), round(state.player.position.y)});
        window.setView(view);

        // Update
        state.update(game_clock.restart().asSeconds());

        // Clear, draw, display
        window.clear(sf::Color::Black);
        state.draw(window);
        window.display();
    }
}