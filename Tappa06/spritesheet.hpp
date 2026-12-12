#pragma once

#include "config.hpp"

/////////////////
// Spritesheet //
/////////////////

struct Spritesheet {
    sf::Texture texture;
    std::vector<sf::IntRect> frames;
    bool looping;
    unsigned current_frame = 0;

    Spritesheet(std::string path, std::vector<sf::IntRect> frames, bool looping);
    
    void next_frame();
};