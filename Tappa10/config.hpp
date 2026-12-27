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
inline constexpr int TIMER = 60;
inline constexpr unsigned FONT_SIZE = 32;

// Physics and player
inline constexpr unsigned CELL_SIZE = 32;
inline constexpr float GRAVITY = 1750.f;
inline constexpr float JUMP_HEIGH = 850.f;
inline constexpr float SPEED = 350.f;
inline constexpr sf::Vector2f PLAYER_STARTING_POS = {13*CELL_SIZE*2+15, 67*CELL_SIZE*2+15};

////////////////////
// World elements //
////////////////////

// Platforms
const std::vector<std::pair<bool, sf::Vector2f>> ALL_PLATFORMS = {
    {false, {56*CELL_SIZE*2,    64*CELL_SIZE*2}},
    {true,  {66*CELL_SIZE*2,    58*CELL_SIZE*2+32}},
    {false, {64*CELL_SIZE*2-25, 56*CELL_SIZE*2}},
    {false, {71*CELL_SIZE*2-30, 50*CELL_SIZE*2}},
    {true,  {64*CELL_SIZE*2,    48*CELL_SIZE*2}},
    {true,  {30*CELL_SIZE*2-32, 22*CELL_SIZE*2}},
    {false, {41*CELL_SIZE*2-32, 14*CELL_SIZE*2}},
    {false, {47*CELL_SIZE*2-10, 14*CELL_SIZE*2}}
};

// Vortexes
const std::vector<sf::Vector2f> ALL_VORTEXES = {
    {68*CELL_SIZE*2-10, 60*CELL_SIZE*2},
    {68*CELL_SIZE*2,    52*CELL_SIZE*2+12},
    {52*CELL_SIZE*2+12, 43*CELL_SIZE*2-15},
    {46*CELL_SIZE*2+44, 43*CELL_SIZE*2-15},
    {40*CELL_SIZE*2+44, 43*CELL_SIZE*2-15},
    {14*CELL_SIZE*2+8,  44*CELL_SIZE*2-5},
    {14*CELL_SIZE*2+8,  41*CELL_SIZE*2+-5},
    {17*CELL_SIZE*2-52, 38*CELL_SIZE*2-5},
    {14*CELL_SIZE*2+8,  35*CELL_SIZE*2-5},
    {17*CELL_SIZE*2-52, 32*CELL_SIZE*2-5},
    {14*CELL_SIZE*2+8,  29*CELL_SIZE*2-5},
    {17*CELL_SIZE*2-52, 26*CELL_SIZE*2-5},
    {35*CELL_SIZE*2-32, 18*CELL_SIZE*2+32},
    {38*CELL_SIZE*2-32, 15*CELL_SIZE*2+32},
    {65*CELL_SIZE*2,    22*CELL_SIZE*2},
    {70*CELL_SIZE*2+32, 22*CELL_SIZE*2}
};

// Glass
const std::vector<sf::Vector2f> ALL_GLASS = {
    {24*CELL_SIZE*2,    48*CELL_SIZE*2},
    {26*CELL_SIZE*2,    48*CELL_SIZE*2},
    {28*CELL_SIZE*2,    48*CELL_SIZE*2},
    {23*CELL_SIZE*2,    25*CELL_SIZE*2},
    {27*CELL_SIZE*2,    25*CELL_SIZE*2},
    {50*CELL_SIZE*2,    16*CELL_SIZE*2},
    {52*CELL_SIZE*2,    17*CELL_SIZE*2},
    {54*CELL_SIZE*2,    18*CELL_SIZE*2},
    {56*CELL_SIZE*2,    19*CELL_SIZE*2},
    {58*CELL_SIZE*2,    20*CELL_SIZE*2},
    {81*CELL_SIZE*2,    25*CELL_SIZE*2}
};