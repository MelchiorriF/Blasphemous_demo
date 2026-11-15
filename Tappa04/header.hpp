///////////////
// Libraries //
///////////////

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <iostream>

/////////////////
// Spritesheet //
/////////////////

struct Spritesheet {
    sf::Texture texture;
    std::vector<sf::IntRect> frames;
    bool looping;
    unsigned current_frame = 0;

    Spritesheet(std::string path, std::vector<sf::IntRect> frames, bool looping);
};

////////////
// Player //
////////////

struct Player {
    sf::Vector2f position;
    float velocity_y = 0;       // To handle jumps
    float speed = 350;          // Horizontal walking speed (in pixels per seconds)
    int direction = 1;          // 1 when facing right, -1 when facing left
    bool on_ground = true;
    bool on_platform = false;

    // Input hold booleans
    bool holding_left = false;
    bool holding_right = false;
    bool holding_jump = false;

    Spritesheet* spritesheet;
    sf::Clock animation_clock;

    Player(sf::Vector2f pos, Spritesheet* sp);
    void reset(sf::Vector2f pos, Spritesheet* sp);

    void move(float delta);
    void start_jump();
    void manage_spritesheet(bool prev_plat);
    void animate();
    void draw(sf::RenderWindow& window);
};

//////////////
// Platform //
//////////////

struct Platform {
    sf::Vector2f position;
    sf::Sprite sprite;
    sf::Vector2i size;

    Platform(bool big, sf::Vector2f pos);

    void draw(sf::RenderWindow& window);
};

///////////
// World //
///////////

struct World {
    std::vector<Platform> platforms;

    World();

    void draw(sf::RenderWindow& window);
};

////////////////////////
// External variables //
////////////////////////

extern sf::Texture tileset;

extern Spritesheet idle;
extern Spritesheet walking;
extern Spritesheet jumping;
extern Spritesheet falling;

extern float gravity;