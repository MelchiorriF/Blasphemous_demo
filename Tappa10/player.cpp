#include "player.hpp"
#include "spritesheet.hpp"

////////////
// Player //
////////////

Player::Player(Assets& my_assets) :
    assets(my_assets)
{}

// Teleport back to the start
void Player::reset() {
    current_sheet = &assets.respawn;
    current_sheet->current_frame = 0;
    animation_clock.restart();

    position = PLAYER_STARTING_POS;
    collision = {{position.x - collision.size.x/2, position.y}, {collision.size.x, 4}};
    hitbox = {{position.x-10, position.y-120},{155, 100}};
    
    direction = 1;

    velocity_y = 0;
    on_ground = true;

    step_index = 0;
    step_sound = 0;
    
    player_state = PlayerState::Alive;
    can_hit = true;
    locked_animation = true;
}

// Move the player according to inputs held
void Player::move(float delta) {
    if (locked_animation) return;

    if (on_ground && holding_jump) start_jump();

    if (on_ground) {
        can_attack = true;
        velocity_y = 0;
        // Step sound management
        if (step_sound == 2 && (holding_left || holding_right)) {
            assets.step_sounds[step_index].play();
            step_index = (step_index+1) % assets.step_sounds.size();
            step_sound = 0;
        }
    }
    else {
        // Free fall
        velocity_y += GRAVITY*delta;
        position.y += velocity_y*delta;
    }

    // Move left and right
    if (holding_left) position.x -= SPEED*delta;
    if (holding_right) position.x += SPEED*delta;

    // Update the position of collisions and hitbox
    collision.position = {position.x - collision.size.x/2, position.y};
    if (direction == 1) hitbox.position = {position.x-10, position.y-120};
    else hitbox.position = {position.x+10-hitbox.size.x, position.y-120};
}

// Change animation, play sound effect, add vertical velocity and change check booleans
void Player::start_jump() {
    if (on_ground) {
        assets.jump_sound.play();
        velocity_y = -JUMP_HEIGH;
        on_ground = false;
        can_attack = true;
        current_sheet = &assets.jumping;
        current_sheet->current_frame = 0;
        animation_clock.restart();
    }
}

// Change animation, play sound effect and change check booleans
void Player::start_attack() {
    if (!on_ground && can_attack && !holding_attack) {
        assets.attack_sound.play();
        can_attack = false;
        holding_attack = true;
        current_sheet = &assets.attack;
        current_sheet->current_frame = 0;
        animation_clock.restart();
    }
}

// Change animation, play sound effect and change check booleans
void Player::die() {
    if (!locked_animation) {
        assets.fade_state = FadeState::FadeOut;
        assets.death_sound.play();
        locked_animation = true;
        current_sheet = &assets.death;
        current_sheet->current_frame = 0;
        animation_clock.restart();
    }
}

// Change animation, play sound effect and change check booleans
void Player::win() {
    if (!locked_animation) {
        assets.fade_state = FadeState::FadeOut;
        locked_animation = true;
        current_sheet = &assets.sheat;
        current_sheet->current_frame = 0;
        animation_clock.restart();
    }
}

// Proceed to the next frame of the animation or change animation
void Player::animate() {
    if (!locked_animation) {
        // Set the direction
        if (holding_left && !holding_right) direction = -1;
        else if (!holding_left && holding_right) direction = 1;
        
        // Get the right spritesheet if not airborne
        if (on_ground) {
            if ((holding_left && !holding_right) || (!holding_left && holding_right)) current_sheet = &assets.walking;
            else current_sheet = &assets.idle;
        }
        // Get the right spritesheet if falling
        else if (current_sheet != &assets.jumping && current_sheet != &assets.attack) current_sheet = &assets.falling;
    }
    
    // Proceed to the next frame
    if (animation_clock.getElapsedTime().asSeconds() > 0.25) {
        if (step_sound < 2) step_sound++;
        if (current_sheet->current_frame == current_sheet->frames.size()-1) {
            // Set the spriteshet to idle if respawn just finished
            if (current_sheet == &assets.respawn) {
                locked_animation = false;
                current_sheet = &assets.idle;
            }
            // Set the spriteshet to falling if a jump or attack just finished
            else if (current_sheet == &assets.jumping || current_sheet == &assets.attack) {
                current_sheet = &assets.falling;
                can_hit = true;
            }
            // Change the state if death or sheat just finished
            else if (current_sheet == &assets.death) player_state = PlayerState::Dead;
            else if (current_sheet == &assets.sheat) player_state = PlayerState::Vicorious;
        }
        current_sheet->next_frame();
        animation_clock.restart();
    }
}

// Draw the player on the canvas
void Player::draw(sf::RenderTarget& target) {
    sf::IntRect frame = current_sheet->frames[current_sheet->current_frame];
    sf::Sprite sprite(current_sheet->texture, frame);
    sprite.setScale({direction*2.f, 2.f});
    sprite.setOrigin({frame.size.x / 2.f, static_cast<float>(frame.size.y)});
    sprite.setPosition({position.x - direction*30, position.y});
    target.draw(sprite);
}