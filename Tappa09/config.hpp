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
inline constexpr int TIMER = 60; // TODO find right length
inline constexpr unsigned FONT_SIZE = 32;

// Physics and player
inline constexpr unsigned CELL_SIZE = 32;
inline constexpr float GRAVITY = 1750.f;
inline constexpr float JUMP_HEIGH = 850.f;
inline constexpr float SPEED = 350.f;
inline constexpr sf::Vector2f PLAYER_STARTING_POS = {WINDOW_WIDTH/2, 5*CELL_SIZE*2};//{WINDOW_WIDTH/2, 53*CELL_SIZE*2+15};

////////////////////
// World elements //
////////////////////

// Platforms
const std::vector<std::pair<bool, sf::Vector2f>> ALL_PLATFORMS = {
    {false, {50*CELL_SIZE*2,    50*CELL_SIZE*2}},
    {true,  {60*CELL_SIZE*2,    44*CELL_SIZE*2+32}},
    {false, {58*CELL_SIZE*2-25, 42*CELL_SIZE*2}},
    {false, {65*CELL_SIZE*2-30, 36*CELL_SIZE*2}},
    {true,  {58*CELL_SIZE*2,    34*CELL_SIZE*2}}
};

// Vortexes
const std::vector<sf::Vector2f> ALL_VORTEXES = {
    {62*CELL_SIZE*2-10, 46*CELL_SIZE*2},
    {62*CELL_SIZE*2,    38*CELL_SIZE*2+12},
    {46*CELL_SIZE*2+12, 29*CELL_SIZE*2-15},
    {40*CELL_SIZE*2+44, 29*CELL_SIZE*2-15},
    {34*CELL_SIZE*2+44, 29*CELL_SIZE*2-15},
    {8*CELL_SIZE*2+8,   30*CELL_SIZE*2-5},
    {8*CELL_SIZE*2+8,   27*CELL_SIZE*2+-5},
    {8*CELL_SIZE*2+8,   24*CELL_SIZE*2-5},
    {11*CELL_SIZE*2-52, 21*CELL_SIZE*2-5},
    {8*CELL_SIZE*2+8,   18*CELL_SIZE*2-5},
    {11*CELL_SIZE*2-52, 15*CELL_SIZE*2-5}
};

// Glass
const std::vector<sf::Vector2f> ALL_GLASS = {
    {18*CELL_SIZE*2,    34*CELL_SIZE*2},
    {20*CELL_SIZE*2,    34*CELL_SIZE*2},
    {22*CELL_SIZE*2,    34*CELL_SIZE*2}
};