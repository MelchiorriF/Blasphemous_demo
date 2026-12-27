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
        sf::IntRect({0,0},{172,62})
    }, false),
    
    death("assets/sprites/player/death.png", {
        sf::IntRect({4,0}, {95,85}),
        sf::IntRect({204,0}, {95,85}),
        sf::IntRect({309,0}, {95,85}),
        sf::IntRect({495,0}, {95,85})
    }, false),

    respawn("assets/sprites/player/respawn.png", {
        sf::IntRect({4*128,0}, {128,248}),
        sf::IntRect({7*128,0}, {128,248}),
        sf::IntRect({0,256}, {128,248}),
        sf::IntRect({3*128,256}, {128,248}),
        sf::IntRect({6*128,256}, {128,248}),
        sf::IntRect({0,2*256}, {128,248}),
        sf::IntRect({6*128,2*256}, {128,248}),
        sf::IntRect({128,3*256}, {128,248}),
        sf::IntRect({7*128,3*256}, {128,248}),
        sf::IntRect({0,4*256}, {128,248})
    }, false),
    
    font("assets/fonts/blasphemous.ttf"),
    jump_sound(jump_buffer),
    attack_sound(attack_buffer),
    vortex_sound(vortex_buffer),
    death_sound(death_buffer)
{
    if (!title.loadFromFile("assets/sprites/UI/title.png")) {
        std::cerr << "Errore nel caricamento del titolo" << std::endl;
        std::exit(1);
    }

    if (!game_over.loadFromFile("assets/sprites/UI/game_over.png")) {
        std::cerr << "Errore nel caricamento del game over" << std::endl;
        std::exit(1);
    }

    if (!tileset.loadFromFile("assets/sprites/level/tileset.png")) {
        std::cerr << "Errore nel caricamento del tileset" << std::endl;
        std::exit(1);
    }

    if (!vortex.loadFromFile("assets/sprites/level/vortex.png")) {
        std::cerr << "Errore nel caricamento del vortice" << std::endl;
        std::exit(1);
    }

    if (!glass.loadFromFile("assets/sprites/level/glass.png")) {
        std::cerr << "Errore nel caricamento del vetro" << std::endl;
        std::exit(1);
    }

    if (!timer_background.loadFromFile("assets/sprites/UI/timer_background.png")) {
        std::cerr << "Errore nel caricamento del timer" << std::endl;
        std::exit(1);
    }

    if (!layer1.loadFromFile("assets/sprites/level/old_maps/TP9_layer1.png")) {
        std::cerr << "Errore nel caricamento della prima mappa" << std::endl;
        std::exit(1);
    }

    if (!layer2.loadFromFile("assets/sprites/level/old_maps/TP9_layer2.png")) {
        std::cerr << "Errore nel caricamento della seconda mappa" << std::endl;
        std::exit(1);
    }

    if (layer1.getSize() != layer2.getSize()) {
        std::cerr << "Errore: le mappe devono avere le stesse dimensioni" << std::endl;
        std::exit(1);
    }

    if (!jump_buffer.loadFromFile("assets/audio/jump_sound.wav")) {
        std::cerr << "Errore nel caricamento del suono del salto" << std::endl;
        std::exit(1);
    }

    if (!attack_buffer.loadFromFile("assets/audio/attack_sound.wav")) {
        std::cerr << "Errore nel caricamento del suono dell'attacco" << std::endl;
        std::exit(1);
    }

    if (!vortex_buffer.loadFromFile("assets/audio/vortex_sound.wav")) {
        std::cerr << "Errore nel caricamento del suono del vortice" << std::endl;
        std::exit(1);
    }

    if (!death_buffer.loadFromFile("assets/audio/death_sound.wav")) {
        std::cerr << "Errore nel caricamento del suono della morte" << std::endl;
        std::exit(1);
    }

    if (!game_music.openFromFile("assets/audio/music_loop.wav")) {
        std::cerr << "Errore nel caricamento del suono della musica di gioco" << std::endl;
        std::exit(1);
    }

    // Load all steps
    for (int i = 0; i < 6; i++) {
        sf::SoundBuffer buffer;
        if (!buffer.loadFromFile("assets/audio/steps/step" + std::to_string(i+1) + ".wav")) {
            std::cerr << "Errore nel caricamento del suono dei passi" << std::endl;
            std::exit(1);
        }
        step_buffers.push_back(buffer);
    }
    for (const auto& buffer : step_buffers) {
        step_sounds.push_back(sf::Sound(buffer));
    }

    // Disable smoothing for pixel font
    font.setSmooth(false);
}