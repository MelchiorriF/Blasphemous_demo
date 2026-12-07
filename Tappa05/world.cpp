#include "world.hpp"

// Platform types
const sf::IntRect small_platform({0,228}, {75,48});
const sf::IntRect big_platform({203,304}, {142,48});

// Element positioning
const std::vector<std::pair<bool, sf::Vector2f>> all_platforms = {
    {true, {500, 520}},
    {false, {350 , 360}},
    {true, {600, 250}},
    {false, {1000, 250}}
};

//////////////
// Platform //
//////////////

Platform::Platform(bool big, sf::Vector2f pos, sf::Texture& texture) :
    sprite(texture) {
    
    if (big) {
        sprite.setTextureRect(big_platform);
        size = big_platform.size*2;
    }
    else {
        sprite.setTextureRect(small_platform);
        size = small_platform.size*2;
    }
    position = pos;
}

void Platform::draw(sf::RenderWindow& window) {
    sprite.setScale({2.f, 2.f});
    sprite.setPosition(position);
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
}

int World::generateMap(sf::Color c) {
    if (c == sf::Color::Black)      return 1;       // Black = ground / underpavement
    if (c == sf::Color::Red)        return 2;       // Red = pavement / rose left
    if (c == sf::Color::Green)      return 3;       // Green = left wall / rose right
    if (c == sf::Color::Blue)       return 4;       // Blue = right wall
    if (c == sf::Color::Yellow)     return 5;       // Yellow = left wall fading down
    if (c == sf::Color::Cyan)       return 6;       // Cyan = right wall fading down
    if (c == sf::Color::Magenta)    return 7;       // Magenta = 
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
    
    sf::Vector2u left_block = getBlockCoords(player.collision.position);
    sf::Vector2u right_block = getBlockCoords({player.collision.position.x + player.collision.size.x, player.collision.position.y});

    int aux = assets.layer1.getSize().y;

    if ((player.holding_right && layer1[right_block.x*aux + right_block.y-1] != 0) ||
    (player.holding_left && layer1[left_block.x*aux + left_block.y-1] != 0)) {

        player.position.x = prev_pos.x;
        player.collision.position.x = prev_pos.x - player.collision.size.x/2;
        left_block = getBlockCoords(player.collision.position);
        right_block = getBlockCoords({player.collision.position.x + player.collision.size.x, player.collision.position.y});
    }

    if (layer1[left_block.x*aux + left_block.y] != 0 || layer1[right_block.x*aux + right_block.y] != 0) {
        player.position.y = 2*CELL_SIZE*left_block.y;
        player.on_ground = true;
    }
    else player.on_ground = false;

    player.on_platform = false;
    for (auto& p : platforms) {
        bool within_x = player.collision.position.x + player.collision.size.x >= p.position.x + 6 && player.collision.position.x <= p.position.x + p.size.x - 6;
        bool crossed_y = prev_pos.y <= p.position.y + 20 && player.position.y >= p.position.y + 20;
        if (within_x && crossed_y && player.velocity_y >= 0) {          // The collision happens only if the character is coming from above
            player.on_platform = true;
            player.position.y = p.position.y + 20;
            break;
        }
    }
}

void World::draw(sf::RenderWindow& window, sf::Vector2f playerPos) {
    drawBackground(window, playerPos);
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

    for (auto& p : platforms)
        p.draw(window);
}

void World::drawBackground(sf::RenderWindow& window, sf::Vector2f playerPos) {
    sprite.setTextureRect({{302,618},{678,396}});
    sprite.setScale({4.f, 4.f});
    sprite.setPosition(playerPos);
    sprite.setOrigin({339,198});
    window.draw(sprite);
    sprite.setOrigin({0,0});

    // TODO: ciclo migliorabile
    sprite.setTextureRect({{484,146},{526,460}});
    sprite.setScale({2.f, 2.f});
    for (float x = -1000; x < 2000; x += 2*526) {
        for (float y = -1000; y < 1000; y += 2*460) {
            sprite.setPosition({x,y});
            window.draw(sprite);
        }
    }    
}

void World::decodeLayer1(sf::Vector2u coords, sf::Vector2f pos, sf::RenderWindow& window) {
    switch (layer1[coords.x*assets.layer1.getSize().y + coords.y]) {
        case 1:
            draw_cell(pos, {{286,160},{CELL_SIZE,CELL_SIZE}}, false, window);   // Ground
            return;
        case 2:
            draw_cell(pos, {{147,118},{CELL_SIZE,CELL_SIZE}}, false, window);   // Pavement
            return;
        case 3:
            draw_cell(pos, {{282,51},{CELL_SIZE,CELL_SIZE}}, true, window);     // Left wall
            return;
        case 4:
            draw_cell(pos, {{282,51},{CELL_SIZE,CELL_SIZE}}, false, window);    // Right wall
            return;
        case 5:
            draw_cell(pos, {{80,160},{CELL_SIZE,CELL_SIZE}}, true, window);     // Left wall down
            return;
        case 6:
            draw_cell(pos, {{80,160},{CELL_SIZE,CELL_SIZE}}, false, window);    // Right wall down
            return;
        default:
            return;
    }
}

void World::decodeLayer2(sf::Vector2u coords, sf::Vector2f pos, sf::RenderWindow& window) {
    switch (layer2[coords.x*assets.layer2.getSize().y + coords.y]) {
        case 1:
            draw_cell(pos, {{147,150},{CELL_SIZE,8}}, false, window);           // Underpavement
            return;
        case 2:
            draw_cell(pos, {{147,150},{CELL_SIZE,8}}, false, window);
            draw_cell(pos, {{289,204},{CELL_SIZE,20}}, false, window);           // Rose left
            return;
        case 3:
            draw_cell(pos, {{147,150},{CELL_SIZE,8}}, false, window);
            draw_cell(pos, {{321,205},{CELL_SIZE,20}}, false, window);           // Rose right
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