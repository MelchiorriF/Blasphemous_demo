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
    
    for (auto& p : all_platforms)
        platforms.push_back(Platform(p.first, p.second, assets.tileset));
}

void World::draw(sf::RenderWindow& window) {
    for (auto& p : platforms)
        p.draw(window);
}