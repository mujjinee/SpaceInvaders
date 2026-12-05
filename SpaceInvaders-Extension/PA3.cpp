// PA3.cpp -- Collision and Score (released solution -- you may replace it with your own PA3.cpp)
#include "PA3.hpp"

// ===================== TODO 1: overlaps ===============================
bool overlaps(Rect a, Rect b) {
    if (a.x + a.w <= b.x) return false;   // a is left of b
    if (b.x + b.w <= a.x) return false;   // a is right of b
    if (a.y + a.h <= b.y) return false;   // a is above b
    if (b.y + b.h <= a.y) return false;   // a is below b
    return true;
}

// ===================== TODO 2: findHit ================================
Enemy* findHit(const Projectile& shot, Fleet& fleet) {
    for (std::unique_ptr<Enemy>& enemy : fleet.enemies()) {
        if (enemy->alive() && overlaps(shot.bounds(), enemy->bounds())) {
            return enemy.get();
        }
    }
    return nullptr;
}

// ===================== TODO 3: Explosion ==============================
Explosion::Explosion(float x, float y) {
    x_ = x;
    y_ = y;
    timeLeft_ = EXPLOSION_TIME;
}

void Explosion::update(float dt) {
    if (dt > 0.0f) timeLeft_ = timeLeft_ - dt;
}

// ===================== TODO 4: handlePlayerShots ======================
int handlePlayerShots(std::vector<Projectile>& shots, Fleet& fleet,
                      std::vector<Explosion>& explosions) {
    int earned = 0;
    for (Projectile& shot : shots) {
        if (!shot.alive() || !shot.friendly()) continue;
        Enemy* target = findHit(shot, fleet);
        if (target == nullptr) continue;
        shot.destroy();
        target->hit();
        if (!target->alive()) {
            earned = earned + target->points();
            explosions.push_back(Explosion(target->x(), target->y()));
        }
    }
    return earned;
}

// ===================== TODO 5: handleEnemyShots =======================
bool handleEnemyShots(std::vector<Projectile>& shots, Player& player) {
    bool wasHit = false;
    for (Projectile& shot : shots) {
        if (!shot.alive() || shot.friendly()) continue;
        if (overlaps(shot.bounds(), player.bounds())) {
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
template <typename T>
void removeDead(std::vector<T>& items) {
    std::vector<T> survivors;
    for (const T& item : items) {
        if (item.alive()) survivors.push_back(item);
    }
    items = survivors;
}

void removeAllDead(std::vector<Projectile>& playerShots,
                   std::vector<Projectile>& enemyShots,
                   std::vector<Explosion>& explosions) {
    removeDead(playerShots);
    removeDead(enemyShots);
    removeDead(explosions);
}
