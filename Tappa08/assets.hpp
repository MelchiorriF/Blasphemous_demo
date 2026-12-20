#pragma once

#include "config.hpp"
#include "spritesheet.hpp"

////////////
// Assets //
////////////

struct Assets {
    // Tileset & UI
    sf::Texture tileset;
    sf::Texture vortex;
    sf::Texture timer_background;

    // Level maps
    sf::Image layer1;
    sf::Image layer2;

    // Player animations
    Spritesheet idle;
    Spritesheet walking;
    Spritesheet jumping;
    Spritesheet falling;
    Spritesheet attack;
    Spritesheet death;
    Spritesheet respawn;

    // Sound effect buffers
    sf::SoundBuffer jump_buffer;
    sf::SoundBuffer attack_buffer;
    sf::SoundBuffer vortex_buffer;
    sf::SoundBuffer death_buffer;
    std::vector<sf::SoundBuffer> step_buffers;

    // Sound effects
    sf::Sound jump_sound;
    sf::Sound attack_sound;
    sf::Sound vortex_sound;
    sf::Sound death_sound;
    std::vector<sf::Sound> step_sounds;

    // Music
    //sf::Music menu_music;
    sf::Music game_music;

    Assets();
};