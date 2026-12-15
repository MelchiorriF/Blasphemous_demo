#pragma once

#include "config.hpp"
#include "spritesheet.hpp"

////////////
// Assets //
////////////

struct Assets {
    sf::Texture tileset;
    sf::Texture vortex;

    sf::Image layer1;
    sf::Image layer2;

    Spritesheet idle;
    Spritesheet walking;
    Spritesheet jumping;
    Spritesheet falling;
    Spritesheet attack;
    Spritesheet death;
    Spritesheet respawn;

    //TODO
    sf::SoundBuffer jump_sound_buffer;
    sf::SoundBuffer attack_sound_buffer;
    sf::SoundBuffer vortex_sound_buffer;
    sf::SoundBuffer death_sound_buffer;

    sf::Sound jump_sound;
    sf::Sound attack_sound;
    sf::Sound vortex_sound;
    sf::Sound death_sound;

    //sf::Music menu_music;
    sf::Music game_music;

    Assets();
};