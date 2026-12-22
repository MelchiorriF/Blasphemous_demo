#include "spritesheet.hpp"

/////////////////
// Spritesheet //
/////////////////

Spritesheet::Spritesheet(std::string path, std::vector<sf::IntRect> frames, bool looping) :
    frames(frames),
    looping(looping)
{
    if (!texture.loadFromFile(path)) {
        std::cerr << "Errore nel caricamento di " << path << std::endl;
        exit(1);
    }
}

// Go to next frame handling looping
void Spritesheet::next_frame() {
    if (looping) {
        current_frame = (current_frame + 1) % frames.size();
    }
    else if (current_frame < frames.size()-1) {
        current_frame++;
    }
}