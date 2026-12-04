// =====================================================================
// PA3.hpp -- Collision and Score (PROVIDED, read-only)
//
// You implement the functions marked "PA3.cpp" in PA3.cpp.
// PA1 and PA2 (the released solutions) are included below and are
// read-only in this PA.
//
// Concepts: pointers and nullptr, -> (W3, W8), pass by reference (W11),
//           function template (W9), virtual points() / hit() (W7).
// =====================================================================
#pragma once
#include "common.hpp"
#include "PA1.hpp"
#include "PA2.hpp"
#include <vector>

const float EXPLOSION_TIME = 0.3f;   // an explosion is shown for 0.3 seconds

// ---------------------------------------------------------------------
// Explosion: a short flash where an enemy was destroyed.
// The game draws it; PA3 creates it and counts its time down.
// ---------------------------------------------------------------------
class Explosion {
public:
    Explosion(float x, float y);   // PA3.cpp  TODO 3
    void update(float dt);         // PA3.cpp  TODO 3

    float x() const { return x_; }                       // provided
    float y() const { return y_; }                       // provided
    float timeLeft() const { return timeLeft_; }         // provided
    bool alive() const { return timeLeft_ > 0.0f; }      // provided

private:
    float x_ = 0.0f;          // where the destroyed enemy was (top-left)
    float y_ = 0.0f;
    float timeLeft_ = 0.0f;   // seconds left; 0 or less = finished
};

// TODO 1. true when a and b share some area. Only touching is NOT overlapping.
bool overlaps(Rect a, Rect b);                                     // PA3.cpp

// TODO 2. The first ALIVE enemy (in vector order) whose rectangle overlaps
// the shot's rectangle, or nullptr when there is none.
Enemy* findHit(const Projectile& shot, Fleet& fleet);              // PA3.cpp

// TODO 4. Check every alive player shot against the fleet.
// Returns the points earned in this call.
int handlePlayerShots(std::vector<Projectile>& shots, Fleet& fleet,
                      std::vector<Explosion>& explosions);         // PA3.cpp

// TODO 5. Check every alive enemy shot against the player.
// Returns true if the player was hit at least once.
bool handleEnemyShots(std::vector<Projectile>& shots, Player& player);   // PA3.cpp

// Provided in PA3.cpp: a player shot and an enemy shot that overlap destroy each other
// (each shot can cancel at most one other shot). Returns how many pairs
// were destroyed.
int cancelShots(std::vector<Projectile>& playerShots,
                std::vector<Projectile>& enemyShots);              // PA3.cpp, provided

// TODO 6. Remove every dead shot and finished explosion, keeping the order.
// Inside PA3.cpp you write ONE function template removeDead<T> and call it
// three times from here.
void removeAllDead(std::vector<Projectile>& playerShots,
                   std::vector<Projectile>& enemyShots,
                   std::vector<Explosion>& explosions);            // PA3.cpp
