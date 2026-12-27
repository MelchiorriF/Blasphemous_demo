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

    sheat("assets/sprites/player/sheat.png", {
        sf::IntRect({3*128,0}, {128,128}),
        sf::IntRect({5*128,0}, {128,128}),
        sf::IntRect({0*128,1*128}, {128,128}),
        sf::IntRect({2*128,1*128}, {128,128}),
        sf::IntRect({4*128,1*128}, {128,128}),
        sf::IntRect({6*128,1*128}, {128,128}),
        sf::IntRect({1*128,2*128}, {128,128}),
        sf::IntRect({3*128,2*128}, {128,128}),
        sf::IntRect({5*128,2*128}, {128,128}),
        sf::IntRect({0*128,3*128}, {128,128}),
        sf::IntRect({2*128,3*128}, {128,128}),
        sf::IntRect({4*128,3*128}, {128,128})
    }, false),
    
    font("assets/fonts/blasphemous.ttf"),
    spawn_sound(spawn_buffer),
    jump_sound(jump_buffer),
    attack_sound(attack_buffer),
    vortex_sound(vortex_buffer),
    death_sound(death_buffer),
    game_over_sound(game_over_buffer),
    victory_sound(victory_buffer)
{
    // Lambda function to load resources
    auto load = [](auto& resource, const std::string& path) {
        if (!resource.loadFromFile(path)) {
            std::cerr << "Errore nel caricamento di: " << path << std::endl;
            std::exit(1);
        }
    };

    // Textures
    load(title,             "assets/sprites/UI/title.png");
    load(game_over,         "assets/sprites/UI/game_over.png");
    load(victory,           "assets/sprites/UI/victory.png");
    load(timer_background,  "assets/sprites/UI/timer_background.png");
    load(tileset,           "assets/sprites/level/new_tileset.png");
    load(vortex,            "assets/sprites/level/vortex.png");
    load(glass,             "assets/sprites/level/glass.png");

    // Maps
    load(layer1, "assets/map/layer1.png");
    load(layer2, "assets/map/layer2.png");
    if (layer1.getSize() != layer2.getSize()) {
        std::cerr << "Errore: le mappe devono avere le stesse dimensioni" << std::endl;
        std::exit(1);
    }

    // Sounds
    load(spawn_buffer,      "assets/audio/spawn_sound.wav");
    load(jump_buffer,       "assets/audio/jump_sound.wav");
    load(attack_buffer,     "assets/audio/attack_sound.wav");
    load(vortex_buffer,     "assets/audio/vortex_sound.wav");
    load(glass_buffer,      "assets/audio/glass.wav");
    load(death_buffer,      "assets/audio/death_sound.wav");
    load(game_over_buffer,  "assets/audio/game_over_sound.wav");
    load(victory_buffer,    "assets/audio/victory_sound.wav");
    
    // Music
    if (!game_music.openFromFile("assets/audio/music_loop.wav")) {
        std::cerr << "Errore nel caricamento del suono della musica di gioco" << std::endl;
        std::exit(1);
    }

    // Steps
    step_buffers.reserve(6);
    step_sounds.reserve(6);
    for (int i = 0; i < 6; i++) {
        step_buffers.emplace_back();
        load(step_buffers.back(), "assets/audio/steps/step" + std::to_string(i+1) + ".wav");
        step_sounds.emplace_back(step_buffers.back());
    }

    // Disable smoothing for pixel font and enable music loop
    font.setSmooth(false);
    game_music.setLooping(true);
}