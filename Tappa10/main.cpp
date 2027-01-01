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

// Constrain aspect ratio using letteboxing to map always the same portion of the world
void handle_resize (const sf::Event::Resized& resized, sf::View& window_view) {
    // Compute the new aspect ratio
    sf::Vector2u new_size = resized.size;
    float new_aspect = static_cast<float>(new_size.x)/static_cast<float>(new_size.y);

    float viewport_width = 1.f;     // Percentage of the window width taken by the game horizontally
    float viewport_height = 1.f;    // Percentage of the window height taken by the game vertially
    float viewport_x = 0.f;         // Size of the left & right black bars
    float viewport_y = 0.f;         // Size of the top & bottom black bars

    if (new_aspect > ASPECT) {      // If now too wide
        viewport_width = ASPECT/new_aspect;
        viewport_x = (1.f - viewport_width)/2.f;
    }
    else {                          // If now too high
        viewport_height = new_aspect/ASPECT;
        viewport_y = (1.f - viewport_height)/2.f;
    }

    sf::FloatRect new_viewport({viewport_x, viewport_y}, {viewport_width, viewport_height});
    window_view.setViewport(new_viewport);
}

// Gain focus
void handle (const sf::Event::FocusGained&, GameState& state) {
    state.pause_game(true);
}

// Lose focus
void handle (const sf::Event::FocusLost&, GameState& state) {
    state.pause_game(false);
}

// Keyboard input press handle
void handle (const sf::Event::KeyPressed& key, GameState& state) {
    if (!state.focus) return;
    if (state.current_scene == Scene::Gameplay && state.player.locked_animation) return;

    // Press any button to start the game
    if (state.current_scene == Scene::Start) {
        state.start_game();
        return;
    }

    // Press any button to try again
    if (state.current_scene == Scene::Finish) {
        if (state.ending.fade_out_elapsed >= state.ending.fade_out_duration) state.reset_game();
        return;
    }

    switch (key.scancode) {
    // K -> jumping attack
    case sf::Keyboard::Scancode::K:
        state.player.start_attack();
        break;
    // A -> move left
    case sf::Keyboard::Scancode::A:
        state.player.holding_left = true;
        break;
    // D -> move right
    case sf::Keyboard::Scancode::D:
        state.player.holding_right = true;
        break;
    // Space -> jump
    case sf::Keyboard::Scancode::Space:
        state.player.holding_jump = true;
        break;
    default:
        return;
    }
}

// Keyboard input release handle
void handle (const sf::Event::KeyReleased& key, GameState& state) {
    if (!state.focus) return;

    switch (key.scancode) {
    case sf::Keyboard::Scancode::K:
        state.player.holding_attack = false;
        break;
    case sf::Keyboard::Scancode::A:
        state.player.holding_left = false;
        break;
    case sf::Keyboard::Scancode::D:
        state.player.holding_right = false;
        break;
    case sf::Keyboard::Scancode::Space:
        state.player.holding_jump = false;
        break;
    default:
        return;
    }
}

// Generic handle
template <typename T>
void handle (T& event, GameState& state) {}

//////////
// Main //
//////////

int main() {
    // Create the window
    sf::RenderWindow window(sf::VideoMode ({WINDOW_WIDTH, WINDOW_HEIGHT}), WINDOW_TITLE);
    window.setVerticalSyncEnabled(true);    // Adjust framerate to monitor's refresh rate

    // Center the window
    sf::VideoMode desktopMode = sf::VideoMode::getDesktopMode();
    window.setPosition({(static_cast<int>(desktopMode.size.x) - WINDOW_WIDTH)/2, (static_cast<int>(desktopMode.size.y) - WINDOW_HEIGHT)/2});

    // Create the offscreen canvas (to always render in native resolution)
    sf::RenderTexture canvas({WINDOW_WIDTH, WINDOW_HEIGHT});
    canvas.setSmooth(false);    // Avoid pixel rounding

    // Load assets and create the gamestate
    Assets assets;
    GameState state(assets);
    state.focus = window.hasFocus();

    // Main clock
    sf::Clock game_clock;
    constexpr float FIXED_DELTA = 1.f / 60.f;
    float accumulator = 0.f;

    // Views
    sf::View canvas_view = canvas.getDefaultView(); // Camera to draw on the canvas
    sf::View window_view = window.getDefaultView(); // Camera to draw canvas and UI on the window

    // Main loop
    while (window.isOpen()) {
        window.handleEvents (
                            [&window](const sf::Event::Closed&) { handle_close(window); },
                            [&window_view](const sf::Event::Resized& event) { handle_resize(event, window_view); },
                            [&state] (const auto& event) { handle(event, state); }
        );

        // Update (clamp to avoid spiral of death)
        accumulator += std::min(game_clock.restart().asSeconds(), 0.20f);
        while (accumulator >= FIXED_DELTA) {
            state.update(FIXED_DELTA);
            accumulator -= FIXED_DELTA;
        }

        // Render everything on the canvas
        canvas_view.setCenter({std::round(state.player.position.x), std::round(state.player.position.y)});
        canvas.setView(canvas_view);
        canvas.clear(sf::Color::Black);
        state.draw(canvas);
        canvas.display();

        // Draw the canvas on the actual window (adding letterboxing)
        window.clear(sf::Color::Black);
        window.setView(window_view);
        sf::Sprite canvas_sprite(canvas.getTexture());
        window.draw(canvas_sprite);
        window.display();
    }
}