#include "assets.hpp"

////////////
// Assets //
////////////

Assets::Assets() :
    idle("assets/sprites/player/idle.png", {
        sf::IntRect({17,40}, {67,72}),
        sf::IntRect({529,40}, {67,72}),
        sf::IntRect({17,168}, {67,72})
    }, true),

    walking("assets/sprites/player/walking.png", {
        sf::IntRect({78,51}, {72,67}),
        sf::IntRect({150,188}, {73,68}),
        sf::IntRect({223,59}, {72,67})
    }, true),

    jumping("assets/sprites/player/jumping.png", {
        sf::IntRect({294,58}, {46,79}),
        sf::IntRect({158,48}, {63,64}),
        sf::IntRect({0,41}, {67,73})
    }, false),

    falling("assets/sprites/player/jumping.png", {
        sf::IntRect({78,47}, {67,72}),
        sf::IntRect({0,41}, {67,73})
    }, true),

    attack("assets/sprites/player/attack.png", {
        sf::IntRect({0,0}, {68,93}),
        //TODO sf::IntRect({78,8}, {40,79}),
        sf::IntRect({122,10},{57,79})
    }, false),
    
    death("assets/sprites/player/death.png", {
        sf::IntRect({4,0}, {95,85}),
        sf::IntRect({204,0}, {95,85}),
        sf::IntRect({309,0}, {95,85}),
        sf::IntRect({495,0}, {95,85})
    }, false) {

    if (!tileset.loadFromFile("assets/sprites/level/tileset.png")) {
        std::cerr << "Errore nel caricamento del tileset" << std::endl;
        std::exit(1);
    }

    if (!vortex.loadFromFile("assets/sprites/level/vortex.png")) {
        std::cerr << "Errore nel caricamento del vortice" << std::endl;
        std::exit(1);
    }

    if (!layer1.loadFromFile("assets/sprites/level/map/TP6_layer1.png")) {
        std::cerr << "Errore nel caricamento della prima mappa" << std::endl;
        std::exit(1);
    }

    if (!layer2.loadFromFile("assets/sprites/level/map/TP6_layer2.png")) {
        std::cerr << "Errore nel caricamento della seconda mappa" << std::endl;
        std::exit(1);
    }

    if (layer1.getSize() != layer2.getSize()) {
        std::cerr << "Errore: le mappe devono avere le stesse dimensioni" << std::endl;
        std::exit(1);
    }
}