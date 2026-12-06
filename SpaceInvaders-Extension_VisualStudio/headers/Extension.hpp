// =====================================================================
// Extension.hpp -- YOUR feature requests go here            (YOUR FILE)
//
// The place for the new classes and functions of your two requests:
// declare them here, and write their code in Extension.cpp.
//
// Both files are already in CMakeLists.txt. Do NOT create new files: a
// new .cpp is not in the build, and the build would break.
// You may also change the other files (Game.hpp, Game.cpp, main.cpp, ...).
// Game.hpp already includes this file, so Game can use your classes.
// =====================================================================
#pragma once
#include "PA1.hpp"      // Player, Projectile, FireControl, Weapon
#include "PA2.hpp"      // Enemy, Fleet
#include "PA3.hpp"      // overlaps, Explosion
#include "PA4.hpp"      // Session, Status
#include "Action.hpp"   // Action: what the player (or an agent) wants to do

// Your classes and functions:


// R2: A diver is a normal one-hit enemy with its own drawing type.
class DiverEnemy : public Enemy {
public:
    DiverEnemy(float x, float y) : Enemy(x, y) {}
    char type() const override { return 'D'; }
};

// R3: A power-up is a rectangle that moves straight down.
struct PowerUp {
    Rect area;
};

constexpr float RAPID_FIRE_TIME = 5.0f;   // seconds
constexpr float RAPID_COOLDOWN = 0.08f;   // seconds between shots

// R4: The boss shares the fleet's movement and collision code.
// It supplies its own hit box and takes several hits to destroy.
class BossEnemy : public Enemy {
public:
    BossEnemy(float x, float y) : Enemy(x, y) {}
    char type() const override { return 'B'; }
    Rect bounds() const override;
    void hit() override;
    int points() const override { return 200; }
    int shotCount() const override { return angry() ? 3 : 1; }
    float fireInterval() const override { return angry() ? 0.55f : Enemy::fireInterval(); }
    int hp() const override { return hp_; }
    int maxHp() const override { return MAX_HP; }
    bool angry() const override { return hp_ <= MAX_HP / 2; }

private:
    static constexpr int MAX_HP = 12;
    int hp_ = MAX_HP;
};

// R5: A valid file entry describes the starting speed and rows of one level.
struct LevelSettings {
    float speed = FLEET_SPEED;
    std::vector<std::string> rows;
};

bool readLevelSettings(const std::string& path, int level, LevelSettings& settings);

// R6: Use the same Action as keyboard input so movement and firing stay shared.
Action chooseAgentAction(const Session& session);
