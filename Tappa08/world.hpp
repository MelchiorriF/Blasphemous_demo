#pragma once

#include "config.hpp"
#include "assets.hpp"
#include "player.hpp"

//////////////
// Platform //
//////////////

struct Platform {
    sf::Vector2f position;
    sf::Sprite sprite;
    sf::Vector2i size;

    Platform(bool big, sf::Vector2f pos, sf::Texture& texture);

    void draw(sf::RenderTarget& target);
};

////////////
// Vortex //
////////////

struct Vortex {
    sf::Vector2f position;
    sf::Sprite sprite;
    bool rotate = false;
    bool usable = true;

    Vortex(sf::Vector2f pos, sf::Texture& texture);

    void hit();
    void animate();
    void draw(sf::RenderTarget& target);
};

///////////
// World //
///////////

struct World {
    std::vector<Platform> platforms;
    std::vector<Vortex> vortexes;
    std::vector<int> layer1;
    std::vector<int> layer2;
    Assets& assets;
    sf::Sprite sprite;
    sf::Clock animation_clock;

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