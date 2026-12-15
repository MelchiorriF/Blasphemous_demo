#include "world.hpp"

//////////////
// Platform //
//////////////

Platform::Platform(bool big, sf::Vector2f pos, sf::Texture& texture) :
    sprite(texture) {
    
    if (big) {
        sprite.setTextureRect(sf::IntRect({203,304},{142,48}));
        size = sf::Vector2i({2*142,2*48});
    }
    else {
        sprite.setTextureRect(sf::IntRect({0,228},{75,48}));
        size = sf::Vector2i({2*75,2*48});
    }
    position = pos;
}

void Platform::draw(sf::RenderWindow& window) {
    sprite.setScale({2.f, 2.f});
    sprite.setPosition(position);
    window.draw(sprite);
}

////////////
// Vortex //
////////////

Vortex::Vortex(sf::Vector2f pos, sf::Texture& texture) :
    sprite(texture) {

    position = pos;
    sprite.setScale({3.f, 3.f});
    sprite.setPosition(position);
    sprite.setTextureRect(sf::IntRect({0,0},{15,15}));
}

void Vortex::hit() {
    sprite.setTextureRect(sf::IntRect({0,30},{15,15}));
    usable = false;
}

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

void Vortex::draw(sf::RenderWindow& window) {
    window.draw(sprite);
}

///////////
// World //
///////////

World::World(Assets& my_assets) :
    assets(my_assets),
    sprite(assets.tileset) {
    
    for (unsigned i = 0; i < assets.layer1.getSize().x; i++) {
        for (unsigned j = 0; j < assets.layer1.getSize().y; j++) {
            layer1.push_back(generateMap(assets.layer1.getPixel({i, j})));
            layer2.push_back(generateMap(assets.layer2.getPixel({i, j})));
        }
    }

    for (auto& p : all_platforms)
        platforms.push_back(Platform(p.first, p.second, assets.tileset));

    for (auto& v : all_vortexes)
        vortexes.push_back(Vortex(v, assets.vortex));
}

int World::generateMap(sf::Color c) {
    if (c == sf::Color::Black)      return 1;       // Black = ground / underpavement
    if (c == sf::Color::Red)        return 2;       // Red = pavement / rose1
    if (c == sf::Color::Green)      return 3;       // Green = left wall / rose2
    if (c == sf::Color::Blue)       return 4;       // Blue = right wall / left wall fading down
    if (c == sf::Color::Yellow)     return 5;       // Yellow = ceiling / right wall fading down
    if (c == sf::Color::Cyan)       return 6;       // Cyan = ??? / left inner corner
    if (c == sf::Color::Magenta)    return 7;       // Magenta = left ledge / right inner corner
    if (c == sf::Color(127,127,127))return 8;       // Grey = right ledge / long railing
    if (c == sf::Color(150,100,50)) return 9;       // Brown1 = spikesbase1 / spikes1
    if (c == sf::Color(150,100,51)) return 10;      // Brown2 = spikesbase2 / spikes2
    if (c == sf::Color(160,75,160)) return 11;      // Purple1 = underceiling start / short railing
    if (c == sf::Color(160,75,161)) return 12;      // Purple2 = underceiling medium / left outer corner
    if (c == sf::Color(160,75,162)) return 13;      // Purple3 = underceiling end / right outer corner
    return 0;                                       // White = nothing
}

sf::Vector2u World::getBlockCoords(sf::Vector2f point) {
    sf::Vector2u block{0,0};
    while (point.x > 2*CELL_SIZE) {
        point.x -= 2*CELL_SIZE;
        block.x++;
    }
    while (point.y >= 2*CELL_SIZE) {
        point.y -= 2*CELL_SIZE;
        block.y++;
    }
    return block;
}

void World::collisions(Player& player, sf::Vector2f prev_pos) {
    
    // Compute the coordinates of the left and right collision points in the grid of the level
    sf::Vector2u left_block = getBlockCoords(player.collision.position);
    sf::Vector2u right_block = getBlockCoords({player.collision.position.x + player.collision.size.x, player.collision.position.y});

    int aux = assets.layer1.getSize().y;

    // Left and right collision detection
    if ((player.on_ground &&
        ((player.holding_left && layer1[left_block.x*aux + left_block.y-1] != 0) ||
        (player.holding_right && layer1[right_block.x*aux + right_block.y-1] != 0))) ||
        (!player.on_ground &&
        ((player.holding_left && layer1[left_block.x*aux + left_block.y] != 0) ||
        (player.holding_right && layer1[right_block.x*aux + right_block.y] != 0))))  {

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
    }

    // Ground collision detection
    if (!player.locked_animation && player.velocity_y >= 0 && (layer1[left_block.x*aux + left_block.y] != 0 || layer1[right_block.x*aux + right_block.y] != 0)) {
        // Fix the vertical position and handle the on_ground boolean
        player.position.y = 2*CELL_SIZE*left_block.y + 15;
        player.on_ground = true;
        for (auto& v : vortexes) v.usable = true;
    }
    else player.on_ground = false;

    // Platform collision detection
    player.on_platform = false;
    for (auto& p : platforms) {
        bool within_x = player.collision.position.x + player.collision.size.x >= p.position.x + 6 && player.collision.position.x <= p.position.x + p.size.x - 6;
        bool crossed_y = prev_pos.y <= p.position.y + 20 && player.position.y >= p.position.y + 20;
        if (within_x && crossed_y && player.velocity_y >= 0) {          // The collision happens only if the character is coming from above
            player.on_platform = true;
            player.position.y = p.position.y + 20;
        }
    }

    // Vortex collision detection
    if (player.current_sheet == &assets.attack) {
        for (auto& v : vortexes) {
            if (v.usable) {
                sf::Vector2f v_center = {v.position.x+15, v.position.y+15};
                if (player.hitbox.contains(v_center)) {
                    player.velocity_y = -jump_height;
                    player.can_attack = true;
                    assets.vortex_sound.play();
                    v.hit();
                    animation_clock.restart();
                }
            }
        }
    }
}

void World::animate() {
    if (animation_clock.getElapsedTime().asSeconds() > 0.25) {
        for (auto& v : vortexes) {
            v.animate();
        }
        animation_clock.restart();
    }
}

void World::draw(sf::RenderWindow& window, sf::Vector2f playerPos) {
    // Sun and clouds behind the level, then windows
    drawBackground(window, playerPos);

    // Decode both matrixes to draw tiles
    sf::Vector2f pos = {0,0};
    for (unsigned i = 0; i < assets.layer1.getSize().x; i++) {
        for (unsigned j = 0; j < assets.layer1.getSize().y; j++) {
            decodeLayer1({i, j}, pos, window);
            decodeLayer2({i, j}, pos, window);
            pos.y += CELL_SIZE*2;
        }
        pos.x += CELL_SIZE*2;
        pos.y = 0;
    }

    // Draw other elements
    for (auto& p : platforms)
        p.draw(window);
    for (auto& v : vortexes)
        v.draw(window);
}

void World::drawBackground(sf::RenderWindow& window, sf::Vector2f playerPos) {
    // Draw the sky
    sprite.setTextureRect({{302,618},{678,396}});
    sprite.setScale({4.f, 4.f});
    sprite.setPosition(playerPos);
    sprite.setOrigin({339,198});
    window.draw(sprite);

    // Draw the windows
    // TODO: fai in modo che siano all'altezza giusta
    sprite.setTextureRect({{484,146},{526,460}});
    sprite.setScale({2.f, 2.f});
    sprite.setOrigin({0,0});
    float dim1 = 2*526.f;
    float dim2 = 2*460.f;
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            sprite.setPosition({(i-2)*dim1, (j-2)*dim2});
            window.draw(sprite);
        }
    }
}

void World::decodeLayer1(sf::Vector2u coords, sf::Vector2f pos, sf::RenderWindow& window) {
    switch (layer1[coords.x*assets.layer1.getSize().y + coords.y]) {
        case 1:
            draw_cell(pos, {{286,160},{CELL_SIZE,CELL_SIZE}}, false, window);
            return;
        case 2:
            draw_cell(pos, {{147,118},{CELL_SIZE,CELL_SIZE}}, false, window);
            return;
        case 3:
            draw_cell(pos, {{282,51},{CELL_SIZE,CELL_SIZE}}, true, window);
            return;
        case 4:
            draw_cell(pos, {{282,51},{CELL_SIZE,CELL_SIZE}}, false, window);
            return;
        case 5:
            draw_cell(pos, {{181,160},{CELL_SIZE,CELL_SIZE}}, false, window);
            return;
        case 6:
            return;
        case 7:
            draw_cell(pos, {{358,3},{CELL_SIZE,CELL_SIZE}}, false, window);
            return;
        case 8:
            draw_cell(pos, {{393,3},{CELL_SIZE,CELL_SIZE}}, false, window);
            return;
        case 9:
            draw_cell(pos, {{286,160},{CELL_SIZE,CELL_SIZE}}, false, window);
            draw_cell(pos, {{391,102},{CELL_SIZE,CELL_SIZE}}, false, window);
            return;
        case 10:
            draw_cell(pos, {{286,160},{CELL_SIZE,CELL_SIZE}}, false, window);
            draw_cell(pos, {{423,102},{CELL_SIZE,CELL_SIZE}}, false, window);
            return;
        case 11:
            draw_cell(pos, {{896,64},{3*CELL_SIZE,CELL_SIZE}}, false, window);
            return;
        case 12:
            draw_cell(pos, {{896,25},{3*CELL_SIZE,CELL_SIZE}}, false, window);
            return;
        case 13:
            draw_cell(pos, {{896,100},{3*CELL_SIZE,CELL_SIZE}}, false, window);
            return;
        default:
            return;
    }
}

void World::decodeLayer2(sf::Vector2u coords, sf::Vector2f pos, sf::RenderWindow& window) {
    switch (layer2[coords.x*assets.layer2.getSize().y + coords.y]) {
        case 1:
            draw_cell(pos, {{147,150},{CELL_SIZE,8}}, false, window);
            return;
        case 2:
            draw_cell(pos, {{147,150},{CELL_SIZE,8}}, false, window);
            draw_cell(pos, {{289,204},{CELL_SIZE,20}}, false, window);
            return;
        case 3:
            draw_cell(pos, {{147,150},{CELL_SIZE,8}}, false, window);
            draw_cell(pos, {{321,205},{CELL_SIZE,20}}, false, window);
            return;
        case 4:
            draw_cell(pos, {{80,160},{CELL_SIZE,CELL_SIZE}}, true, window);
            return;
        case 5:
            draw_cell(pos, {{80,160},{CELL_SIZE,CELL_SIZE}}, false, window);
            return;
        case 6:
            draw_cell(pos, {{251,160},{CELL_SIZE,CELL_SIZE}}, true, window);
            return;
        case 7:
            draw_cell(pos, {{251,160},{CELL_SIZE,CELL_SIZE}}, false, window);
            return;
        case 8:
            draw_cell(pos, {{625,0},{5*CELL_SIZE,2*CELL_SIZE}}, false, window);
            return;
        case 9:
            draw_cell(pos, {{391,70},{CELL_SIZE,CELL_SIZE}}, false, window);
            return;
        case 10:
            draw_cell(pos, {{423,70},{CELL_SIZE,CELL_SIZE}}, false, window);
            return;
        case 11:
            draw_cell(pos, {{799,0},{2*CELL_SIZE,2*CELL_SIZE}}, false, window);
            return;
        case 12:
            draw_cell(pos, {{216,160},{CELL_SIZE,CELL_SIZE}}, false, window);
            return;
        case 13:
            draw_cell(pos, {{216,160},{CELL_SIZE,CELL_SIZE}}, true, window);
            return;
        default:
            return;
    }
}

void World::draw_cell(sf::Vector2f position, sf::IntRect texture_rect, bool flip, sf::RenderWindow& window) {
    if (flip) {
        sprite.setScale({-2.f, 2.f});
        position.x += 2*CELL_SIZE;
    }
    else sprite.setScale({2.f, 2.f});
    sprite.setTextureRect(texture_rect);
    sprite.setPosition(position);
    window.draw(sprite);
}