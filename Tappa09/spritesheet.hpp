#pragma once

#include "config.hpp"

/////////////////
// Spritesheet //
/////////////////

struct Spritesheet {
    sf::Texture texture;
    std::vector<sf::IntRect> frames;
    unsigned current_frame = 0;
    bool looping;

    Spritesheet(std::string path, std::vector<sf::IntRect> frames, bool looping);
    
    void next_frame();
};