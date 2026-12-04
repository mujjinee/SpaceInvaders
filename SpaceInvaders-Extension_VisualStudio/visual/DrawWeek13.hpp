// =====================================================================
// DrawWeek13.hpp -- drawing for PA3 and PA4 objects     (PROVIDED, visual)
//
// Like Draw.hpp, these functions only READ your objects.
// You do not need to change this file for PA1-PA4.
// =====================================================================
#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "PA3.hpp"
#include "PA4.hpp"

// Every explosion that is still alive (PA3): a burst of squares that
// spreads out as explosion.timeLeft() runs down.
void drawExplosions(sf::RenderTarget& window, const std::vector<Explosion>& explosions);

// The top-5 table (PA4), with its top-left corner at (x, y).
void drawHighScores(sf::RenderTarget& window, const HighScores& table, float x, float y);

// The "type your name" box after a top-5 result.
void drawNameEntry(sf::RenderTarget& window, const std::string& name, int rank);
