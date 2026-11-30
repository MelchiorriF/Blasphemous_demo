#include "spritesheet.hpp"

/////////////////
// Spritesheet //
/////////////////

Spritesheet::Spritesheet(std::string path, std::vector<sf::IntRect> frames, bool looping) {
    if (!texture.loadFromFile(path)) {
        std::cerr << "Errore nel caricamento di " << path << std::endl;
        exit(1);
    }
    this->frames = frames;
    this->looping = looping;
}