// =====================================================================
// PA3.cpp -- Collision and Score                         (YOU WRITE THIS)
//
// PA1 (Player, Projectile, Weapon) and PA2 (Enemy, Fleet) are provided:
// they are the released solutions, read-only in this PA.
//
// Work TODO by TODO. After each TODO, run its test group:
//     TODO 1-2 -> group 1    TODO 3-4 -> group 2
//     TODO 5   -> group 3    TODO 6   -> group 4
// cancelShots (after TODO 5) is provided: read it, do not change it.
// Do not add main(), printing, or SFML code to this file.
// =====================================================================
#include "PA3.hpp"

// ===================== TODO 1: overlaps ===============================
// Two rectangles overlap when they share some area. It is easier to test
// the four ways they can MISS each other:
//     a is completely left of b:   a.x + a.w <= b.x
//     a is completely right of b:  b.x + b.w <= a.x
//     a is completely above b:     a.y + a.h <= b.y
//     a is completely below b:     b.y + b.h <= a.y
// If any of these is true, return false. Otherwise return true.
// (Using <= means rectangles that only TOUCH do not overlap.)
bool overlaps(Rect a, Rect b) {
    return a.x + a.w > b.x && b.x + b.w > a.x &&
           a.y + a.h > b.y && b.y + b.h > a.y;
}

// ===================== TODO 2: findHit ================================
// Look through the fleet's enemies in order. Return a pointer to the FIRST
// enemy that is alive AND whose bounds() overlaps shot.bounds().
// If no enemy is hit, return nullptr.
//
//     for (std::unique_ptr<Enemy>& enemy : fleet.enemies()) { ... }
//
// enemy.get() gives the plain Enemy* stored inside the unique_ptr. The
// fleet still owns the enemy; the pointer you return only REFERS to it.
Enemy* findHit(const Projectile& shot, Fleet& fleet) {
    const Rect shotBounds = shot.bounds();
    for (const auto& enemy : fleet.enemies()) {
        if (enemy->alive() && overlaps(shotBounds, enemy->bounds())) {
            return enemy.get();
        }
    }
    return nullptr;
}

// ===================== TODO 3: Explosion ==============================
// Constructor: store x and y; the explosion lasts EXPLOSION_TIME seconds
// (timeLeft_ = EXPLOSION_TIME).
Explosion::Explosion(float x, float y)
    : x_(x), y_(y), timeLeft_(EXPLOSION_TIME) {}

// update: if dt is positive, subtract it from timeLeft_.
void Explosion::update(float dt) {
    if (dt > 0.0f) {
        timeLeft_ -= dt;
    }
}

// ===================== TODO 4: handlePlayerShots ======================
// For every shot in shots that is alive AND friendly (the loop and the
// first check are given):
//   4a. Enemy* target = findHit(shot, fleet);  if target is nullptr, continue.
//   4b. Destroy the shot, then call target->hit().
//       (hit() is virtual: an ArmoredEnemy only loses armor.)
//   4c. If the target is now dead (!target->alive()):
//       add target->points() to earned, and
//       push_back an Explosion(target->x(), target->y()) to explosions.
// Return earned.
// The & in "vector<Projectile>& shots" means you change the caller's real
// vector, not a copy -- so the loop uses Projectile& too.
int handlePlayerShots(std::vector<Projectile>& shots, Fleet& fleet,
                      std::vector<Explosion>& explosions) {
    int earned = 0;
    for (Projectile& shot : shots) {
        if (!shot.alive() || !shot.friendly()) continue;   // given: skip these

        Enemy* target = findHit(shot, fleet);
        if (target == nullptr) continue;

        shot.destroy();
        target->hit();
        if (!target->alive()) {
            earned += target->points();
            explosions.push_back(Explosion(target->x(), target->y()));
        }
    }
    return earned;
}

// ===================== TODO 5: handleEnemyShots =======================
// For every shot that is alive and NOT friendly: if it overlaps the
// player's bounds(), destroy the shot and call player.takeDamage().
// Return true if at least one shot hit the player.
bool handleEnemyShots(std::vector<Projectile>& shots, Player& player) {
    bool wasHit = false;
    for (Projectile& shot : shots) {
        if (shot.alive() && !shot.friendly() && overlaps(shot.bounds(), player.bounds())) {
            shot.destroy();
            player.takeDamage();
            wasHit = true;
        }
    }
    return wasHit;
}

// ===================== PROVIDED: cancelShots (read it) ===============
// A player shot and an enemy shot that meet destroy each other.
// Nested loops: for every alive shot of mine, look for an alive shot of
// theirs that overlaps it. After a match, break: "mine" is gone, so one
// shot cancels at most ONE other shot. Returns the number of pairs.
int cancelShots(std::vector<Projectile>& playerShots,
                std::vector<Projectile>& enemyShots) {
    int cancelled = 0;
    for (Projectile& mine : playerShots) {
        if (!mine.alive()) continue;
        for (Projectile& theirs : enemyShots) {
            if (theirs.alive() && overlaps(mine.bounds(), theirs.bounds())) {
                mine.destroy();
                theirs.destroy();
                cancelled++;
                break;
            }
        }
    }
    return cancelled;
}

// ===================== TODO 6: removeDead<T> and removeAllDead ========
// In PA1 you read Weapon::removeDead, for Projectile only. Now write it
// ONCE as a function template, so it works for any type T that has an
// alive() function -- here Projectile AND Explosion.
//
//     template <typename T>
//     void removeDead(std::vector<T>& items) {
//         1. make an empty std::vector<T> survivors
//         2. push_back every item whose alive() is true
//         3. items = survivors;
//     }
//
template <typename T>
void removeDead(std::vector<T>& items) {
    std::vector<T> survivors;
    for (const T& item : items) {
        if (item.alive()) {
            survivors.push_back(item);
        }
    }
    items = survivors;
}


// TODO 6b: call your template three times: for playerShots, enemyShots
// and explosions. The compiler makes one version for vector<Projectile>
// and one for vector<Explosion>.
void removeAllDead(std::vector<Projectile>& playerShots,
                   std::vector<Projectile>& enemyShots,
                   std::vector<Explosion>& explosions) {
    removeDead(playerShots);
    removeDead(enemyShots);
    removeDead(explosions);
}
