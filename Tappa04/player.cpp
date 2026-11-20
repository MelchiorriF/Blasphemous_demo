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
    collision = {{position.x - 35, position.y}, {70, 4}};
    velocity_y = 0;
    direction = 1;
    on_ground = true;
    on_platform = false;
    holding_left = false;
    holding_right = false;
    holding_jump = false;
    current_sheet = &assets.idle;
    animation_clock.restart();
}

void Player::move(float delta) {
    if (on_ground || on_platform)
        velocity_y = 0;
    else {
        velocity_y += gravity;
        position.y += velocity_y;
    }

    if (holding_left) position.x -= speed*delta;
    if (holding_right) position.x += speed*delta;
    if (holding_jump && (on_ground || on_platform)) start_jump();

    if (direction == 1) collision.position = {position.x - 35, position.y};
    else collision.position = {position.x - collision.size.x + 35, position.y};
}

void Player::start_jump() {
    if (on_ground || on_platform) {
        current_sheet = &assets.jumping;
        current_sheet->current_frame = 0;
        velocity_y = -20;
        on_ground = false;
        on_platform = false;
    }
}

void Player::manage_spritesheet(bool prev_plat) {
    if (on_ground || on_platform) {
        if ((holding_left && !holding_right) || (!holding_left && holding_right)) current_sheet = &assets.walking;
        else current_sheet = &assets.idle;
    }
    else if (prev_plat && !holding_jump) {
        current_sheet = &assets.falling;
    }
    else {
        current_sheet = &assets.jumping;
    }
}

void Player::animate() {
    if (holding_left && !holding_right) direction = -1;
    else if (!holding_left && holding_right) direction = 1;
    
    if (animation_clock.getElapsedTime().asSeconds() > 0.25) {
        if (current_sheet->looping) {
            current_sheet->current_frame = (current_sheet->current_frame + 1) % current_sheet->frames.size();
        }
        else if (current_sheet->current_frame < current_sheet->frames.size()-1) {
            current_sheet->current_frame++;
        }
        animation_clock.restart();
    }
}

void Player::draw(sf::RenderWindow& window) {
    sf::Sprite sprite(current_sheet->texture, current_sheet->frames[current_sheet->current_frame]);
    if (direction == -1) sprite.setScale({-2.f, 2.f});
    else sprite.setScale({2.f, 2.f});
    sprite.setOrigin({current_sheet->frames[current_sheet->current_frame].size.x / 2.f, (float)current_sheet->frames[current_sheet->current_frame].size.y});
    sprite.setPosition({position.x - direction*30, position.y});
    window.draw(sprite);

    //TODO
    sf::RectangleShape r;
    r.setPosition(collision.position);
    r.setFillColor(sf::Color::Red);
    r.setSize(collision.size);
    window.draw(r);

    sf::CircleShape c1;
    c1.setPosition(position);
    c1.setFillColor(sf::Color::Blue);
    c1.setRadius(5);
    window.draw(c1);

    sf::CircleShape c2;
    c2.setPosition({position.x - direction*34, position.y});
    c2.setFillColor(sf::Color::Green);
    c2.setRadius(5);
    window.draw(c2);
}