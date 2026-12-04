// =====================================================================
// Game.hpp -- connects your PA objects into one game   (PROVIDED)
//
// WEEK 13 version: the full game.
//   PA1 Player, FireControl, Weapon     PA2 Fleet and the enemies
//   PA3 collisions, score, explosions   PA4 Session (win/lose/restart)
//                                           and HighScores (file)
//
// Game uses NO SFML: it is plain C++. main.cpp reads the keyboard and
// draws; Game only updates your objects. Read Game.cpp to see, step by
// step, when each of your functions is called.
// =====================================================================
#pragma once
#include "PA1.hpp"
#include "PA2.hpp"
#include "PA3.hpp"
#include "PA4.hpp"
#include "Action.hpp"   // struct Action: what the player wants this frame
#include "Extension.hpp"   // EXTENSION: your own classes
#include <string>
#include <vector>

class Game {
public:
    Game();

    // One frame of the game: dt seconds have passed, action = the keys.
    void update(Action action, float dt);

    void restart();   // key R: a new round (PA4 Session::reset)
    void testHit();   // key H: the ship loses one life (to test PA4 game over)

    void selectFeature(int feature);   // F5 menu: 1 through 6 match the assignment numbers.
    bool levelsEnabled() const { return feature_ == 1 || feature_ == 4 || feature_ == 5; }
    bool agentOn() const { return agentOn_; }
    const Enemy* divingEnemy() const { return divingEnemy_.get(); }
    const std::vector<PowerUp>& powerUps() const { return powerUps_; }
    float rapidTime() const { return rapidTime_; }
    int level() const { return level_; }
    void nextLevel();     // key N: R1, jump to the next level (demo key)
    void toggleAgent();   // key Tab: R6, switch between you and the agent

    // After a round with a top-5 score, the player types a name.
    bool enteringName() const { return enteringName_; }
    void typeLetter(char letter);
    void eraseLetter();
    void confirmName();

    // Read access for drawing (main.cpp)
    const Session& session() const { return session_; }
    const std::vector<Explosion>& explosions() const { return explosions_; }
    const HighScores& highScores() const { return highScores_; }
    const std::string& typedName() const { return name_; }
    int newRank() const { return newRank_; }
    int best() const;                      // best score so far
    bool shipVisible() const;              // false while the ship blinks
    std::string paStatus() const { return paStatus_; }

private:
    int feature_ = 0;              // 0 = original game before any feature is selected.
    float levelSpeed_ = FLEET_SPEED;
    int startingEnemies_ = 36;    // Used to count how many enemies have disappeared.
    float diveTimer_ = 4.0f;      // R2: seconds until another diver leaves the fleet.
    std::unique_ptr<Enemy> divingEnemy_;  // Ownership moves here while the enemy dives.
    std::vector<PowerUp> powerUps_;       // R3: items that are still falling.
    float rapidTime_ = 0.0f;             // R3: seconds left on the effect.
    bool agentOn_ = false;              // R6: true when the computer has the controls.
    int level_ = 1;                // R1: every new run starts at level 1.
    Session session_;                      // PA4: owns player, weapons, fleet
    std::vector<Explosion> explosions_;    // PA3
    HighScores highScores_;                // PA4
    float enemyFireTimer_ = 1.0f;          // seconds until an enemy shoots
    float hitFlash_ = 0.0f;                // seconds the ship is safe after a hit
    bool enteringName_ = false;
    std::string name_;
    int newRank_ = 0;
    std::string paStatus_;

    void buildLevel();
    void updateDiver(float dt);
    void updatePowerUps(float dt);
    void enemiesShoot(float dt);
    void roundOver();
};
