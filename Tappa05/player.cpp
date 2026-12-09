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
    velocity_y = 0;
    direction = 1;
    on_ground = true;
    on_platform = false;
    holding_left = false;
    holding_right = false;
    holding_jump = false;
    can_attack = true;
    is_dying = false;
    current_sheet = &assets.idle;
    animation_clock.restart();
}

void Player::move(float delta) {
    if (is_dying) return;

    if (holding_jump && (on_ground || on_platform)) start_jump();

    if (on_ground || on_platform) {
        can_attack = true;
        velocity_y = 0;
    }
    else {
        velocity_y += gravity*delta;
        position.y += velocity_y*delta;
    }

    if (holding_left) position.x -= speed*delta;
    if (holding_right) position.x += speed*delta;

    collision.position = {position.x - collision.size.x/2, position.y};
}

void Player::start_jump() {
    if (on_ground || on_platform) {
        current_sheet = &assets.jumping;
        current_sheet->current_frame = 0;
        velocity_y = -850;
        on_ground = false;
        on_platform = false;
        can_attack = true;
        animation_clock.restart();
    }
}

void Player::start_attack() {
    if (!on_ground && !on_platform && can_attack) {
        can_attack = false;
        current_sheet = &assets.attack;
        current_sheet->current_frame = 0;
        animation_clock.restart();
    }
}

void Player::die() {
    if (!is_dying) {
        is_dying = true;
        current_sheet = &assets.death;
        current_sheet->current_frame = 0;
        animation_clock.restart();
    }
}

void Player::animate() {
    
    if (!is_dying) {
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
        if (current_sheet->looping) {
            current_sheet->current_frame = (current_sheet->current_frame + 1) % current_sheet->frames.size();
        }
        else if (current_sheet->current_frame < current_sheet->frames.size()-1) {
            current_sheet->current_frame++;
        }
        // Set the spriteshet to falling if a jump or attack just finished
        else if (current_sheet == &assets.jumping || current_sheet == &assets.attack) {
            current_sheet = &assets.falling;
        }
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
    r.setPosition(collision.position);
    r.setFillColor(sf::Color::Red);
    r.setSize(collision.size);
    window.draw(r);

    sf::CircleShape c1;
    c1.setPosition(position);
    c1.setFillColor(sf::Color::Blue);
    c1.setOrigin({5,5});
    c1.setRadius(5);
    window.draw(c1);

    sf::CircleShape c2;
    c2.setPosition({position.x - direction*34, position.y});
    c2.setFillColor(sf::Color::Green);
    c2.setOrigin({5,5});
    c2.setRadius(5);
    window.draw(c2);

    sf::CircleShape c3;
    c3.setPosition(collision.position);
    c3.setFillColor(sf::Color::Yellow);
    c3.setOrigin({5,5});
    c3.setRadius(5);
    window.draw(c3);
    */
}