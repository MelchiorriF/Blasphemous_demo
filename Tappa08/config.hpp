#pragma once

///////////////
// Libraries //
///////////////

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <cmath>
#include <vector>
#include <string>
#include <iostream>

///////////////
// Constexpr //
///////////////

// Window and UI
inline constexpr const char* window_title = "Blasphemous demo";
inline constexpr int window_width = 1280;
inline constexpr int window_height = 720;
inline constexpr sf::Vector2f timer_position = {10.f, 10.f};

// Physics and player
inline constexpr unsigned CELL_SIZE = 32;
inline constexpr float gravity = 1750.f;
inline constexpr float jump_height = 850.f;
inline constexpr sf::Vector2f player_starting_position = {window_width/2, 16*CELL_SIZE*2+15};

////////////////////
// World elements //
////////////////////

// Platforms
const std::vector<std::pair<bool, sf::Vector2f>> all_platforms = {
    {false, {50*CELL_SIZE*2, 13*CELL_SIZE*2}},
    {true, {58*CELL_SIZE*2, 7*CELL_SIZE*2+32}},
    {false, {56*CELL_SIZE*2-25, 5*CELL_SIZE*2}},
};

// Vortexes
const std::vector<sf::Vector2f> all_vortexes = {
    {60*CELL_SIZE*2-10, 9*CELL_SIZE*2}
};