#pragma once

#include "config.hpp"
#include "assets.hpp"

////////////////
// Background //
////////////////

struct Background {
    sf::Sprite sprite;

    Background(Assets& assets);

    void draw(sf::RenderWindow& window);
};

//////////////
// Platform //
//////////////

struct Platform {
    sf::Vector2f position;
    sf::Sprite sprite;
    sf::Vector2i size;

    Platform(bool big, sf::Vector2f pos, sf::Texture& texture);

    void draw(sf::RenderWindow& window);
};

///////////
// World //
///////////

struct World {
    std::vector<Platform> platforms;
    Assets& assets;

    World(Assets& my_assets);

    void draw(sf::RenderWindow& window);
};