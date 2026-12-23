#pragma once

#include "config.hpp"
#include "assets.hpp"
#include "player.hpp"
#include "world.hpp"
#include "death.hpp"
#include "menu.hpp"

///////////
// Scene //
///////////

enum struct Scene {
    Start,
    Gameplay,
    DeathScreen
};

///////////////
// GameState //
///////////////

struct GameState {
    Menu menu;
    Death death;
    Player player;
    World world;
    Assets& assets;
    sf::Clock timer;
    bool focus = false;

    // To show the main menu
    Scene current_scene = Scene::Start;

    // To handle music
    bool music_fading_in = false;
    float fade_in_elapsed = 0.f;
    float fade_in_duration = 3.f;

    GameState(Assets& assets);

    void start_game();
    void reset_game();
    void pause_game(bool has_focus);
    void update(float delta);
    void draw(sf::RenderTarget& target);
    void draw_UI(sf::RenderTarget& target);
};