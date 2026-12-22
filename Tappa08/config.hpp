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
inline constexpr const char* WINDOW_TITLE = "Blasphemous demo";
inline constexpr int WINDOW_WIDTH = 1280;
inline constexpr int WINDOW_HEIGHT = 720;
inline constexpr float ASPECT = static_cast<float>(WINDOW_WIDTH)/static_cast<float>(WINDOW_HEIGHT);
inline constexpr sf::Vector2f TIMER_POSITION = {15.f, 15.f};
inline constexpr sf::Vector2 TIME_LEFT_POSITION = {66.f, 39.f};
inline constexpr int TIMER = 10; // TODO find right length
inline constexpr unsigned FONT_SIZE = 32;

// Physics and player
inline constexpr unsigned CELL_SIZE = 32;
inline constexpr float GRAVITY = 1750.f;
inline constexpr float JUMP_HEIGH = 850.f;
inline constexpr float SPEED = 350.f;
inline constexpr sf::Vector2f PLAYER_STARTING_POS = {WINDOW_WIDTH/2, 16*CELL_SIZE*2+15};

////////////////////
// World elements //
////////////////////

// Platforms
const std::vector<std::pair<bool, sf::Vector2f>> ALL_PLATFORMS = {
    {false, {50*CELL_SIZE*2, 13*CELL_SIZE*2}},
    {true, {58*CELL_SIZE*2, 7*CELL_SIZE*2+32}},
    {false, {56*CELL_SIZE*2-25, 5*CELL_SIZE*2}},
};

// Vortexes
const std::vector<sf::Vector2f> ALL_VORTEXES = {
    {60*CELL_SIZE*2-10, 9*CELL_SIZE*2}
};