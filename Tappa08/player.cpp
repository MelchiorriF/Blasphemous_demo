#include "player.hpp"
#include "spritesheet.hpp"

////////////
// Player //
////////////

Player::Player(Assets& my_assets) :
    assets(my_assets)
{}

void Player::reset() {
    position = player_starting_position;
    collision = {{position.x - collision.size.x/2, position.y}, {collision.size.x, 4}};
    hitbox = {{position.x-10, position.y-120},{155, 100}};
    velocity_y = 0;
    direction = 1;
    on_ground = true;
    on_platform = false;
    step_sound = true;
    holding_left = false;
    holding_right = false;
    holding_jump = false;
    holding_attack = false;
    can_attack = true;
    locked_animation = true;
    current_sheet = &assets.respawn;
    current_sheet->current_frame = 0;
    animation_clock.restart();
}

void Player::move(float delta) {
    if (locked_animation) return;

    if (holding_jump && (on_ground || on_platform)) start_jump();

    if (on_ground || on_platform) {
        can_attack = true;
        velocity_y = 0;
        // Step sound management
        if (step_sound && (holding_left || holding_right)) {
            assets.step_sounds[step_index].play();
            step_index = (step_index+1) % assets.step_sounds.size();
            step_sound = false;
        }
    }
    else {
        velocity_y += gravity*delta;
        position.y += velocity_y*delta;
    }

    if (holding_left) position.x -= speed*delta;
    if (holding_right) position.x += speed*delta;

    collision.position = {position.x - collision.size.x/2, position.y};
    if (direction == 1) hitbox.position.x = position.x-10;
    else hitbox.position.x = position.x+10-hitbox.size.x;
    hitbox.position.y = position.y-120;
}

void Player::start_jump() {
    if (on_ground || on_platform) {
        assets.jump_sound.play();
        current_sheet = &assets.jumping;
        current_sheet->current_frame = 0;
        velocity_y = -jump_height;
        on_ground = false;
        on_platform = false;
        can_attack = true;
        animation_clock.restart();
    }
}

void Player::start_attack() {
    if (!on_ground && !on_platform && can_attack && !holding_attack) {
        can_attack = false;
        holding_attack = true;
        assets.attack_sound.play();
        current_sheet = &assets.attack;
        current_sheet->current_frame = 0;
        animation_clock.restart();
    }
}

void Player::die() {
    if (!locked_animation) {
        locked_animation = true;
        assets.death_sound.play();
        current_sheet = &assets.death;
        current_sheet->current_frame = 0;
        animation_clock.restart();
    }
}

void Player::animate() {
    if (!locked_animation) {
        // Set the direction
        if (holding_left && !holding_right) direction = -1;
        else if (!holding_left && holding_right) direction = 1;
        
        // Get the right spritesheet if not airborne, or if just fell from platform
        if (on_ground || on_platform) {
            if ((holding_left && !holding_right) || (!holding_left && holding_right)) current_sheet = &assets.walking;
            else current_sheet = &assets.idle;
        }
        else if (current_sheet != &assets.jumping && current_sheet != &assets.attack) current_sheet = &assets.falling;
    }
    
    // Animate (proceed to the next frame, handling looping)
    if (animation_clock.getElapsedTime().asSeconds() > 0.25) {
        step_sound = true;
        if (current_sheet->current_frame == current_sheet->frames.size()-1) {
            // Set the spriteshet to idle if respawn just finished
            if (current_sheet == &assets.respawn) {
                locked_animation = false;
                current_sheet = &assets.idle;
            }
            // Set the spriteshet to falling if a jump or attack just finished
            else if (current_sheet == &assets.jumping || current_sheet == &assets.attack) {
                current_sheet = &assets.falling;
            }
        }
        current_sheet->next_frame();
        animation_clock.restart();
    }
}

void Player::draw(sf::RenderWindow& window) {
    sf::Sprite sprite(current_sheet->texture, current_sheet->frames[current_sheet->current_frame]);
    sprite.setScale({direction*2.f, 2.f});
    sprite.setOrigin({current_sheet->frames[current_sheet->current_frame].size.x / 2.f, static_cast<float>(current_sheet->frames[current_sheet->current_frame].size.y)});
    sprite.setPosition({position.x - direction*30, position.y});
    window.draw(sprite);

    //TODO remove
    /*
    sf::RectangleShape r;
    r.setPosition(hitbox.position);
    r.setOutlineThickness(1);
    r.setOutlineColor(sf::Color::Red);
    r.setFillColor(sf::Color::Transparent);
    r.setSize(hitbox.size);
    window.draw(r);

    sf::CircleShape c1;
    c1.setPosition(position);
    c1.setFillColor(sf::Color::Yellow);
    c1.setOrigin({5,5});
    c1.setRadius(5);
    window.draw(c1);

    sf::RectangleShape b;
    b.setPosition(collision.position);
    b.setFillColor(sf::Color::Blue);
    b.setSize(collision.size);
    window.draw(b);
    */
}