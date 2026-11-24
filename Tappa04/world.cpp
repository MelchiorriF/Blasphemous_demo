#include "world.hpp"

// Platform types
const sf::IntRect small_platform({0,228}, {75,48});
const sf::IntRect big_platform({203,304}, {142,48});

// Element positioning
const std::vector<std::pair<bool, sf::Vector2f>> all_platforms = {
    {true, {500, 520}},
    {false, {350 , 360}},
    {true, {600, 250}},
    {false, {1000, 250}}
};

////////////////
// Background //
////////////////

Background::Background(Assets& assets) :
    sprite(assets.background) { // Member Initializer List (no empty constructor sf::Sprite)
    
    sprite.setTextureRect(bg_dim);
    sprite.setScale({2.f, 2.f});
}

void Background::draw(sf::RenderWindow& window) {
    window.draw(sprite);
}

//////////////
// Platform //
//////////////

Platform::Platform(bool big, sf::Vector2f pos, sf::Texture& texture) :
    sprite(texture) {
    
    if (big) {
        sprite.setTextureRect(big_platform);
        size = big_platform.size*2;
    }
    else {
        sprite.setTextureRect(small_platform);
        size = small_platform.size*2;
    }
    position = pos;
}

void Platform::draw(sf::RenderWindow& window) {
    sprite.setScale({2.f, 2.f});
    sprite.setPosition(position);
    window.draw(sprite);
}

///////////
// World //
///////////

World::World(Assets& my_assets) :
    assets(my_assets) {
    
    for (unsigned i = 0; i < assets.layer1.getSize().x; i++) {
        for (unsigned j = 0; j < assets.layer1.getSize().y; j++) {
            layer1.push_back(generateMap(assets.layer1.getPixel({i, j})));
            layer2.push_back(generateMap(assets.layer2.getPixel({i, j})));
        }
    }

    for (auto& p : all_platforms)
        platforms.push_back(Platform(p.first, p.second, assets.tileset));
}

int World::generateMap(sf::Color c) {
    if (c == sf::Color::Black)      return 1;       // Black = ground / underpavement
    if (c == sf::Color::Red)        return 2;       // Red = pavement / rose left
    if (c == sf::Color::Green)      return 3;       // Green = left wall / rose right
    if (c == sf::Color::Blue)       return 4;       // Blue = right wall
    if (c == sf::Color::Yellow)     return 5;       // Yellow = left wall down
    if (c == sf::Color::Cyan)       return 6;       // Cyan = right wall down
    if (c == sf::Color::Magenta)    return 7;       // Magenta = 
    return 0;                                       // White = nothing
}

void World::decodeLayer1(sf::Vector2u coords, sf::Vector2f pos, sf::RenderWindow& window) {
    switch (layer1[coords.x*assets.layer1.getSize().y + coords.y]) {
        case 1:
            draw_cell(pos, {{286,160},{cell_size,cell_size}}, false, window);   // Ground
            return;
        case 2:
            draw_cell(pos, {{147,118},{cell_size,cell_size}}, false, window);   // Pavement
            return;
        case 3:
            draw_cell(pos, {{282,51},{cell_size,cell_size}}, true, window);     // Left wall
            return;
        case 4:
            draw_cell(pos, {{282,51},{cell_size,cell_size}}, false, window);    // Right wall
            return;
        case 5:
            draw_cell(pos, {{80,160},{cell_size,cell_size}}, true, window);     // Left wall down
            return;
        case 6:
            draw_cell(pos, {{80,160},{cell_size,cell_size}}, false, window);    // Right wall down
            return;
        default:
            return;
    }
}

void World::decodeLayer2(sf::Vector2u coords, sf::Vector2f pos, sf::RenderWindow& window) {
    switch (layer2[coords.x*assets.layer2.getSize().y + coords.y]) {
        case 1:
            draw_cell(pos, {{147,150},{cell_size,8}}, false, window);           // Underpavement
            return;
        case 2:
            draw_cell(pos, {{147,150},{cell_size,8}}, false, window);
            draw_cell(pos, {{289,204},{cell_size,20}}, false, window);           // Rose left
            return;
        case 3:
            draw_cell(pos, {{147,150},{cell_size,8}}, false, window);
            draw_cell(pos, {{321,205},{cell_size,20}}, false, window);           // Rose right
            return;
        default:
            return;
    }
}

void World::draw_cell(sf::Vector2f position, sf::IntRect texture_rect, bool flip, sf::RenderWindow& window) {
    sf::Sprite sprite(assets.tileset);
    if (flip) {
        sprite.setScale({-2.f, 2.f});
        position.x += 2*cell_size;
    }
    else sprite.setScale({2.f, 2.f});
    sprite.setTextureRect(texture_rect);
    sprite.setPosition(position);
    window.draw(sprite);
}

void World::draw(sf::RenderWindow& window) {
    sf::Vector2f pos = {0,0};
    for (unsigned i = 0; i < assets.layer1.getSize().x; i++) {
        for (unsigned j = 0; j < assets.layer1.getSize().y; j++) {
            decodeLayer1({i, j}, pos, window);
            decodeLayer2({i, j}, pos, window);
            pos.y += cell_size*2;
        }
        pos.x += cell_size*2;
        pos.y = 0;
    }

    for (auto& p : platforms)
        p.draw(window);
}