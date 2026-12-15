#pragma once

///////////////
// Libraries //
///////////////

#include <SFML/Graphics.hpp>
#include <cmath>
#include <vector>
#include <string>
#include <iostream>

///////////////
// Constexpr //
///////////////

inline constexpr const char* window_title = "Blasphemous demo";
inline constexpr int window_width = 1280;
inline constexpr int window_height = 864;

inline constexpr unsigned CELL_SIZE = 32;
inline constexpr float ground = 12*CELL_SIZE*2; //TODO +16
inline constexpr float gravity = 1500.f;

inline constexpr sf::Vector2f player_starting_position = {window_width/2, ground};