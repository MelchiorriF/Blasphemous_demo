#pragma once

#include "config.hpp"
#include "assets.hpp"
#include "player.hpp"

//////////////
// Platform //
//////////////

struct Platform {    
    sf::Sprite sprite;
    sf::Vector2f position;
    sf::Vector2i size;

    Platform(bool big, sf::Texture& texture, sf::Vector2f position);

    void draw(sf::RenderTarget& target);
};

////////////
// Vortex //
////////////

struct Vortex {
    sf::Sprite sprite;
    sf::Vector2f position;
    bool rotate = false;
    bool usable = true;

    Vortex(sf::Texture& texture, sf::Vector2f position);

    void hit();
    void animate();
    void draw(sf::RenderTarget& target);
};

///////////
// Glass //
///////////

struct Glass {
    sf::Sprite sprite;
    sf::Vector2f position;
    bool intact = true;

    Glass(sf::Texture& texture, sf::Vector2f position);

    void shatter();
    void animate();
    void draw(sf::RenderTarget& target);
};

///////////
// World //
///////////

struct World {
    Assets& assets;
    sf::Sprite sprite;
    sf::Clock animation_clock;

    // World elements
    std::vector<Platform> platforms;
    std::vector<Vortex> vortexes;
    std::vector<Glass> glass;

    // Map
    std::vector<int> layer1;
    std::vector<int> layer2;

    World(Assets& my_assets);

    int generateMap(sf::Color c);
    sf::Vector2u getBlockCoords(sf::Vector2f point);
    void collisions(Player& player, sf::Vector2f prev_pos);
    void animate();
    void draw(sf::RenderTarget& target, sf::Vector2f playerPos);
    void drawBackground(sf::RenderTarget& target, sf::Vector2f playerPos);
    void decodeLayer1(sf::Vector2u coords, sf::Vector2f pos, sf::RenderTarget& target);
    void decodeLayer2(sf::Vector2u coords, sf::Vector2f pos, sf::RenderTarget& target);
    void draw_cell(sf::Vector2f position, sf::IntRect texture_rect, bool flip, sf::RenderTarget& target);
};