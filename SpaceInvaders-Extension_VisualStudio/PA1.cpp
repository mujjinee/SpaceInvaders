// PA1.cpp -- Player and Projectiles (released solution -- you may replace it with your own PA1.cpp)
#include "PA1.hpp"

// ===================== TODO 1: Player constructor =====================
Player::Player() {
    x_ = PLAYER_START_X;
    lives_ = START_LIVES;
}

// ===================== TODO 2: Player::move ===========================
void Player::move(int direction, float dt) {
    if (direction > 1) direction = 1;
    if (direction < -1) direction = -1;
    if (dt < 0.0f) dt = 0.0f;
    x_ = x_ + direction * PLAYER_SPEED * dt;
    if (x_ < PLAYER_MIN_X) x_ = PLAYER_MIN_X;
    if (x_ > PLAYER_MAX_X) x_ = PLAYER_MAX_X;
}

// ===================== TODO 3: damage, alive, bounds ==================
void Player::takeDamage() {
    if (lives_ > 0) lives_ = lives_ - 1;
}

bool Player::isAlive() const {
    return lives_ > 0;
}

Rect Player::bounds() const {
    return {x_, PLAYER_Y, PLAYER_W, PLAYER_H};
}

// ===================== TODO 4: Projectile =============================
Projectile::Projectile(float x, float y, bool friendly) {
    x_ = x;
    y_ = y;
    friendly_ = friendly;
    alive_ = true;
}

void Projectile::update(float dt) {
    if (!alive_ || dt < 0.0f) return;
    if (friendly_) y_ = y_ - PLAYER_SHOT_SPEED * dt;
    else           y_ = y_ + ENEMY_SHOT_SPEED * dt;
    if (y_ < SHOT_MIN_Y || y_ > SHOT_MAX_Y) alive_ = false;
}

Rect Projectile::bounds() const {
    return {x_, y_, SHOT_W, SHOT_H};
}

// ===================== TODO 5: FireControl ============================
void FireControl::update(float dt) {
    if (dt > 0.0f) remaining_ = remaining_ - dt;
    if (remaining_ < 0.0f) remaining_ = 0.0f;
}

bool FireControl::tryShoot(float cooldown) {
    if (remaining_ > 0.0f) return false;
    remaining_ = cooldown;   // R3: the caller can choose a shorter delay.
    return true;
}

// ===================== PROVIDED: Weapon (read it, do not change it) ====
// Weapon is already written for you. Read it: it shows two W11 ideas that
// you will write yourself in PA3.
// shots_ is a vector<Projectile> holding every shot still in the game.

// fire: add a new Projectile(x, y, friendly) to the end of shots_.
void Weapon::fire(float x, float y, bool friendly) {
    shots_.push_back(Projectile(x, y, friendly));
}

// updateAll: call update(dt) on EVERY shot in shots_.
// The & matters: "Projectile& shot" is the real shot in the vector.
// Without it, shot would be a copy -- the copy would move, the real one not.
void Weapon::updateAll(float dt) {
    for (Projectile& shot : shots_) {
        shot.update(dt);
    }
}

// removeDead: keep only the shots that are still alive, in the same order.
// Build a new vector of survivors, then replace shots_ with it.
void Weapon::removeDead() {
    std::vector<Projectile> survivors;
    for (const Projectile& shot : shots_) {
        if (shot.alive()) survivors.push_back(shot);
    }
    shots_ = survivors;
}
