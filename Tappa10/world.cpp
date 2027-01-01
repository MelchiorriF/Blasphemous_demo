#include "world.hpp"

//////////////
// Platform //
//////////////

Platform::Platform(bool big, sf::Texture& texture, sf::Vector2f position) :
    sprite(texture),
    position(position)
{
    // Load the right sprite
    if (big) {
        sprite.setTextureRect(sf::IntRect({203,304},{142,48}));
        size = sf::Vector2i({2*142,2*48});
    }
    else {
        sprite.setTextureRect(sf::IntRect({0,228},{75,48}));
        size = sf::Vector2i({2*75,2*48});
    }
    sprite.setScale({2.f, 2.f});
    sprite.setPosition(position);
}

void Platform::draw(sf::RenderTarget& target) {
    target.draw(sprite);
}

////////////
// Vortex //
////////////

Vortex::Vortex(sf::Texture& texture, sf::Vector2f position) :
    sprite(texture),
    position(position)
{
    sprite.setScale({3.f, 3.f});
    sprite.setPosition(position);
    sprite.setTextureRect(sf::IntRect({0,0},{15,15}));
}

// Change the sprite and update the check boolean
void Vortex::hit() {
    sprite.setTextureRect(sf::IntRect({0,30},{15,15}));
    usable = false;
}

// Spin the sprite
void Vortex::animate() {
    rotate = !rotate;
    if (usable) {
        if (rotate) sprite.setTextureRect(sf::IntRect({0,15},{15,15}));
        else sprite.setTextureRect(sf::IntRect({0,0},{15,15}));
    }
    else {
        if (rotate) sprite.setTextureRect(sf::IntRect({15,15},{15,15}));
        else sprite.setTextureRect(sf::IntRect({15,0},{15,15}));
    }
}

void Vortex::draw(sf::RenderTarget& target) {
    target.draw(sprite);
}

///////////
// Glass //
///////////

Glass::Glass(sf::Texture& texture, sf::SoundBuffer& buffer, sf::Vector2f position) :
    sprite(texture),
    position(position),
    shatter(buffer)
{
    sprite.setScale({2.f, 2.f});
    sprite.setPosition(position);
}

// Increase the ticks (one each quarter of a second)
void Glass::animate() {
    if(num_ticks == 0 || num_ticks == disappeared) return;
    if (num_ticks == 1) shatter.play();
    num_ticks++;
}

// Draw the correct frame based on the number of ticks
void Glass::draw(sf::RenderTarget& target) {
    if (num_ticks < breaking) sprite.setTextureRect(sf::IntRect({0,0},{64,26}));
    else if (num_ticks < broken) sprite.setTextureRect(sf::IntRect({74,0},{64,26}));
    else if (num_ticks < disappeared) sprite.setTextureRect(sf::IntRect({2*74,0},{64,29}));
    else sprite.setTextureRect(sf::IntRect({0,0},{1,1}));
    target.draw(sprite);
}

///////////
// World //
///////////

World::World(Assets& my_assets) :
    assets(my_assets),
    sprite(assets.tileset)
{
    // Lambda function to convert the pixel color in the image to the integer to store in the vector
    auto generateMap = [](sf::Color c) -> int {
        if (c == sf::Color::Black)      return 1;       // Black = ground / underpavement
        if (c == sf::Color::Red)        return 2;       // Red = pavement / rose1
        if (c == sf::Color::Green)      return 3;       // Green = left wall / rose2
        if (c == sf::Color::Blue)       return 4;       // Blue = right wall / left wall fading down
        if (c == sf::Color::Yellow)     return 5;       // Yellow = ceiling / right wall fading down
        if (c == sf::Color::Cyan)       return 6;       // Cyan = end of level / left inner corner
        if (c == sf::Color::Magenta)    return 7;       // Magenta = left ledge / right inner corner
        if (c == sf::Color(127,127,127))return 8;       // Grey = right ledge / long railing
        if (c == sf::Color(150,100,50)) return 9;       // Brown1 = spikesbase1 / spikes1
        if (c == sf::Color(150,100,51)) return 10;      // Brown2 = spikesbase2 / spikes2
        if (c == sf::Color(160,75,160)) return 11;      // Purple1 = underceiling start / short railing
        if (c == sf::Color(160,75,161)) return 12;      // Purple2 = underceiling middle / left outer corner
        if (c == sf::Color(160,75,162)) return 13;      // Purple3 = underceiling end / right outer corner
        return 0;                                       // White = nothing
    };

    // Populate vectors layer1 and layer2
    for (unsigned i = 0; i < assets.layer1.getSize().x; i++) {
        for (unsigned j = 0; j < assets.layer1.getSize().y; j++) {
            layer1.push_back(generateMap(assets.layer1.getPixel({i, j})));
            layer2.push_back(generateMap(assets.layer2.getPixel({i, j})));
        }
    }

    // Create all platforms
    for (auto& p : ALL_PLATFORMS)
        platforms.push_back(Platform(p.first, assets.tileset, p.second));

    // Create all vortexes
    for (auto& v : ALL_VORTEXES)
        vortexes.push_back(Vortex(assets.vortex, v));

    // Create all glass bridges
    for (auto& g : ALL_GLASS)
        glass.push_back(Glass(assets.glass, assets.glass_buffer, g));
}

// Respawn all glass bridges
void World::reset() {
    for (auto& g : glass)
        g.num_ticks = 0;
}

// Animates the vortexes spinning and the glass bridges breaking
void World::animate() {
    if (animation_clock.getElapsedTime().asSeconds() > 0.25) {
        for (auto& v : vortexes)
            v.animate();

        for (auto& g : glass)
            g.animate();

        animation_clock.restart();
    }
}

// Check all collisions affecting the player
void World::collisions(Player& player, sf::Vector2f prev_pos) {

    // Lambda function to convert a point into the coordinates of the map pixel it is inside of
    auto getBlockCoords = [](sf::Vector2f point) -> sf::Vector2u {
        unsigned x = point.x/(2*CELL_SIZE);
        unsigned y = point.y/(2*CELL_SIZE);
        return {x,y};
    };

    // Lambda function to check glass and platform collisions (the collision happens only if the player is coming from above)
    auto check_one_way = [&](float left, float right, float top) -> bool {
        bool within_x = player.collision.position.x + player.collision.size.x >= left && player.collision.position.x <= right;
        bool crossed_y = prev_pos.y <= top && player.position.y >= top;
            if (within_x && crossed_y && player.velocity_y >= 0) {
                player.on_ground = true;
                player.position.y = top;
                return true;
            }
        return false;
    };

    // Compute the coordinates of the left and right collision points in the grid of the level
    sf::Vector2u left_block = getBlockCoords(player.collision.position);
    sf::Vector2u right_block = getBlockCoords({player.collision.position.x + player.collision.size.x, player.collision.position.y});

    // To access vectors as matrixes
    int aux = assets.layer1.getSize().y;

    // Left and right collision detection (grounded and in free fall)
    if ((player.on_ground &&
        ((player.holding_left && layer1[left_block.x*aux + left_block.y-1] != 0) ||
        (player.holding_right && layer1[right_block.x*aux + right_block.y-1] != 0))) ||
        (!player.on_ground &&
        ((player.holding_left && layer1[left_block.x*aux + left_block.y] != 0) ||
        (player.holding_right && layer1[right_block.x*aux + right_block.y] != 0)))) {

        // Revert the illegal movement and the player's collision
        player.position.x = prev_pos.x;
        player.collision.position.x = prev_pos.x - player.collision.size.x/2;

        // Compute the corrected block coordinates of the collision points (for ground collision detection)
        left_block = getBlockCoords(player.collision.position);
        right_block = getBlockCoords({player.collision.position.x + player.collision.size.x, player.collision.position.y});
    }

    // Spikes detection
    if (layer1[left_block.x*aux + left_block.y] == 9 || layer1[left_block.x*aux + left_block.y] == 10) {
        player.position.y = 2*CELL_SIZE*left_block.y + 25;
        player.die();
        return;
    }

    // Victory detection
    if (layer1[left_block.x*aux + left_block.y] == 6) {
        player.position.y = 2*CELL_SIZE*left_block.y + CELL_SIZE + 15;
        player.win();
        return;
    }

    // Ground collision detection
    if (!player.locked_animation && player.velocity_y >= 0 &&
        (layer1[left_block.x*aux + left_block.y] != 0 || layer1[right_block.x*aux + right_block.y] != 0)) {

        // Avoid phasing through blocks (count the number of solid blocks vertically)
        int count = 0;
        while (layer1[left_block.x*aux + left_block.y - (count+1)] != 0 ||
            layer1[right_block.x*aux + right_block.y - (count+1)] != 0) {
            count++;
        }
        player.position.y = 2*CELL_SIZE*(left_block.y - count) + 15;
        player.on_ground = true;
    }
    else player.on_ground = false;

    // Glass collision detection
    if (!player.on_ground) {
        for (auto& g : glass) {
            // If the glass is broken there is no collision
            if (g.num_ticks >= g.broken) continue;
            if (check_one_way(g.position.x, g.position.x+4*CELL_SIZE, g.position.y+15.f) && g.num_ticks == 0) g.num_ticks = 1;
        }
    }

    // Platform collision detection
    if (!player.on_ground) {
        for (auto& p : platforms)
            check_one_way(p.position.x+6.f, p.position.x+p.size.x-6.f, p.position.y+20.f);
    }

    // If the player is not airborne, vortexes become usable again
    if (player.on_ground) for (auto& v : vortexes) v.usable = true;

    // Vortex collision detection (triggers a double jump)
    if (player.current_sheet == &assets.attack && player.can_hit) {
        for (auto& v : vortexes) {
            if (!v.usable) continue;
            sf::Vector2f v_center = {v.position.x+15, v.position.y+15};
            if (player.hitbox.contains(v_center)) {
                assets.vortex_sound.play();
                player.velocity_y = -JUMP_HEIGH;
                player.can_attack = true;
                player.can_hit = false;
                v.hit();
                animation_clock.restart();
            }
        }
    }
}

void World::draw(sf::RenderTarget& target, sf::Vector2f playerPos) {
    drawBackground(target, playerPos);
    drawLevel(target);

    // Draw other elements
    for (auto& p : platforms)
        p.draw(target);
    for (auto& v : vortexes)
        v.draw(target);
    for (auto& g : glass)
        g.draw(target);
}

// Draws the sun and clouds behind the level, then the windows
void World::drawBackground(sf::RenderTarget& target, sf::Vector2f playerPos) {
    // Draw the sky
    sprite.setTextureRect({{1094,146},{678,396}});
    sprite.setScale({4.f, 4.f});
    sprite.setPosition(playerPos);
    sprite.setOrigin({678/2.f,396/2.f});
    target.draw(sprite);

    // Draw the windows
    sprite.setTextureRect({{435,146},{644,460}});
    sprite.setScale({2.f, 2.f});
    sprite.setOrigin({0,0});
    float dim1 = 2*644.f;
    float dim2 = 2*460.f;
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 6; j++) {
            sprite.setPosition({i*dim1, j*dim2});
            target.draw(sprite);
        }
    }
}

// Decode both matrixes to draw all the tiles
void World::drawLevel(sf::RenderTarget& target) {
    unsigned width = assets.layer1.getSize().x;
    unsigned height = assets.layer1.getSize().y;

    // Lambda function to draw a single tile
    auto draw_cell = [&](sf::Vector2f position, sf::IntRect texture_rect, bool flip) {
        if (flip) {
            sprite.setScale({-2.f, 2.f});
            position.x += CELL_SIZE*2.f;
        }
        else sprite.setScale({2.f, 2.f});
        sprite.setTextureRect(texture_rect);
        sprite.setPosition(position);
        target.draw(sprite);
    };
    
    // Cycling on every pixel
    sf::Vector2f pos = {0, 0};
    for (unsigned i = 0; i < width; i++) {
        for (unsigned j = 0; j < height; j++) {
            // To access the vector as a matrix
            unsigned idx = i * height + j;

            // Decode layer1
            switch (layer1[idx]) {
                case 1:
                    draw_cell(pos, {{286,160},{CELL_SIZE,CELL_SIZE}}, false);
                    break;
                case 2:
                    draw_cell(pos, {{147,118},{CELL_SIZE,CELL_SIZE}}, false);
                    break;
                case 3:
                    draw_cell(pos, {{282,51},{CELL_SIZE,CELL_SIZE}}, true);
                    break;
                case 4:
                    draw_cell(pos, {{282,51},{CELL_SIZE,CELL_SIZE}}, false);
                    break;
                case 5:
                    draw_cell(pos, {{181,160},{CELL_SIZE,CELL_SIZE}}, false);
                    break;
                case 6:
                    draw_cell(pos, {{147,118},{CELL_SIZE,CELL_SIZE}}, false);
                    break;
                case 7:
                    draw_cell(pos, {{358,3},{CELL_SIZE,CELL_SIZE}}, false);
                    break;
                case 8:
                    draw_cell(pos, {{393,3},{CELL_SIZE,CELL_SIZE}}, false);
                    break;
                case 9:
                    draw_cell(pos, {{286,160},{CELL_SIZE,CELL_SIZE}}, false);
                    draw_cell(pos, {{391,102},{CELL_SIZE,CELL_SIZE}}, false);
                    break;
                case 10:
                    draw_cell(pos, {{286,160},{CELL_SIZE,CELL_SIZE}}, false);
                    draw_cell(pos, {{423,102},{CELL_SIZE,CELL_SIZE}}, false);
                    break;
                case 11:
                    draw_cell(pos, {{895,64},{3*CELL_SIZE,CELL_SIZE}}, false);
                    break;
                case 12:
                    draw_cell(pos, {{895,25},{3*CELL_SIZE,CELL_SIZE}}, false);
                    break;
                case 13:
                    draw_cell(pos, {{895,100},{3*CELL_SIZE,CELL_SIZE}}, false);
                    break;
                default:
                    break;
            }

            // Decode layer2
            switch (layer2[idx]) {
                case 1:
                    draw_cell(pos, {{147,150},{CELL_SIZE,8}}, false);
                    break;
                case 2:
                    draw_cell(pos, {{147,150},{CELL_SIZE,8}}, false);
                    draw_cell(pos, {{289,204},{CELL_SIZE,20}}, false);
                    break;
                case 3:
                    draw_cell(pos, {{147,150},{CELL_SIZE,8}}, false);
                    draw_cell(pos, {{321,205},{CELL_SIZE,20}}, false);
                    break;
                case 4:
                    draw_cell(pos, {{80,160},{CELL_SIZE,CELL_SIZE}}, true);
                    break;
                case 5:
                    draw_cell(pos, {{80,160},{CELL_SIZE,CELL_SIZE}}, false);
                    break;
                case 6:
                    draw_cell(pos, {{251,160},{CELL_SIZE,CELL_SIZE}}, true);
                    break;
                case 7:
                    draw_cell(pos, {{251,160},{CELL_SIZE,CELL_SIZE}}, false);
                    break;
                case 8:
                    draw_cell(pos, {{625,0},{5*CELL_SIZE,2*CELL_SIZE}}, false);
                    break;
                case 9:
                    draw_cell(pos, {{391,70},{CELL_SIZE,CELL_SIZE}}, false);
                    break;
                case 10:
                    draw_cell(pos, {{423,70},{CELL_SIZE,CELL_SIZE}}, false);
                    break;
                case 11:
                    draw_cell(pos, {{799,0},{2*CELL_SIZE,2*CELL_SIZE}}, false);
                    break;
                case 12:
                    draw_cell(pos, {{216,160},{CELL_SIZE,CELL_SIZE}}, false);
                    break;
                case 13:
                    draw_cell(pos, {{216,160},{CELL_SIZE,CELL_SIZE}}, true);
                    break;
                default:
                    break;
            }
            pos.y += CELL_SIZE*2;
        }
        pos.x += CELL_SIZE*2;
        pos.y = 0;
    }
}