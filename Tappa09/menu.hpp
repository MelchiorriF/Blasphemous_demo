#pragma once

#include "config.hpp"
#include "assets.hpp"

//////////
// Page //
//////////

enum struct Page {
    Main,
    Options,
    Controls
};

//////////
// Menu //
//////////

struct Menu {
    Assets& assets;
    Page current_page = Page::Main;
    int selected_index = 0;

    Menu(Assets& my_assets);

    void update(float delta);
    void draw(sf::RenderTarget& target);
};