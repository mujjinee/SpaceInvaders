// =====================================================================
// DrawExtension.hpp -- pictures for the feature requests (PROVIDED, visual)
//
// Every picture you need for R1 ... R6 is here, ready to use.
// These functions know NOTHING about your classes: you pass plain
// values (a Rect, a number, true/false), so your design stays yours.
//
// Already called: drawKeys (from main.cpp) and drawDiver (from drawFleet).
// The others are not called yet: when a request works, add the call in
// main.cpp, in step 3 (draw). README.md lists the call for each request.
// You do not need to change this file.
// =====================================================================
#pragma once
// sf::RenderTarget& window = the window (or any other surface SFML can draw on).
#include <SFML/Graphics.hpp>
#include <string>
#include "common.hpp"   // Rect

// ---- the keys -------------------------------------------------------
// The keys, in the bottom-right corner:
//     ESC QUIT  N NEXT  TAB AI OFF
// agentOn == true shows "AI ON" in green (R6). main.cpp already calls
// this with false.
void drawKeys(sf::RenderTarget& window, bool agentOn);

// ---- R1 Levels -------------------------------------------------------
// "LEVEL 2 OF 6" in the top bar.
void drawLevel(sf::RenderTarget& window, int level, int levelCount);

// A big line of text in the middle of the screen, for example "LEVEL 2"
// or "BOSS" for a moment when a level starts. (Optional.)
void drawBanner(sf::RenderTarget& window, const std::string& text, sf::Color color);

// ---- R2 Diver --------------------------------------------------------
// The green diver, stretched over area. drawFleet() already calls this
// for every enemy in a Fleet whose type() returns 'D'. Call it yourself
// only for a diver that you keep somewhere else.
void drawDiver(sf::RenderTarget& window, Rect area);

// ---- R3 Power-up -----------------------------------------------------
// One falling power-up: a green box, stretched over area (18 x 18 looks right).
void drawPowerUp(sf::RenderTarget& window, Rect area);

// "RAPID" and a bar in the bottom bar. The bar is full when timeLeft ==
// fullTime and empty when timeLeft == 0. Call it only while rapid fire is on.
void drawRapidFire(sf::RenderTarget& window, float timeLeft, float fullTime);

// ---- R4 Boss ---------------------------------------------------------
// The boss, stretched over area (136 x 56 looks right), with its HP bar
// and the number "HP 14" above it. angry == true draws the boss and the
// bar in red: use it for the changed attack from half HP on.
void drawBoss(sf::RenderTarget& window, Rect area, int hp, int maxHp, bool angry);

// ---- R6 Agent --------------------------------------------------------
// No new function: drawKeys (above) shows "AI ON" when you pass true.
