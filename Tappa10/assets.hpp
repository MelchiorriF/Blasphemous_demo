#pragma once

#include "config.hpp"
#include "spritesheet.hpp"

////////////////
// FadeStatus //
////////////////

enum class FadeState {
    None,
    FadeIn,
    FadeOut
};

////////////
// Assets //
////////////

struct Assets {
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
    Spritesheet sheat;

    // Tileset & UI
    sf::Font font;
    sf::Texture title;
    sf::Texture game_over;
    sf::Texture victory;
    sf::Texture timer_background;
    sf::Texture tileset;
    sf::Texture vortex;
    sf::Texture glass;

    // Sound effect buffers
    sf::SoundBuffer spawn_buffer;
    sf::SoundBuffer jump_buffer;
    sf::SoundBuffer attack_buffer;
    sf::SoundBuffer vortex_buffer;
    sf::SoundBuffer glass_buffer;
    sf::SoundBuffer death_buffer;
    sf::SoundBuffer game_over_buffer;
    sf::SoundBuffer victory_buffer;
    std::vector<sf::SoundBuffer> step_buffers;

    // Sound effects
    sf::Sound spawn_sound;
    sf::Sound jump_sound;
    sf::Sound attack_sound;
    sf::Sound vortex_sound;
    sf::Sound death_sound;
    sf::Sound game_over_sound;
    sf::Sound victory_sound;
    std::vector<sf::Sound> step_sounds;

    // Music
    sf::Music game_music;
    FadeState fade_state = FadeState::None;

    Assets();
};