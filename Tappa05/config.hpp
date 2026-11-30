#pragma once

///////////////
// Libraries //
///////////////

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <iostream>

///////////////
// Constexpr //
///////////////

inline constexpr const char* window_title = "Blasphemous demo";
inline constexpr int window_width = 1280;
inline constexpr int window_height = 864;

inline constexpr unsigned cell_size = 32;
inline constexpr float ground = 12*cell_size*2 + 16;
inline constexpr float gravity = 1500.f;

inline constexpr sf::Vector2f player_starting_position = {window_width/2, ground};
inline constexpr sf::IntRect bg_dim({6,4}, {640,432});