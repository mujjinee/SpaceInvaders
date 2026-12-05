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

    // EXTENSION: these two keys are already connected in main.cpp, but the
    // functions are EMPTY (see Game.cpp). Fill them in if you build R1 / R6.
    void nextLevel();     // key N:   R1, jump to the next level (demo key)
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
    Session session_;                      // PA4: owns player, weapons, fleet
    std::vector<Explosion> explosions_;    // PA3
    HighScores highScores_;                // PA4
    float enemyFireTimer_ = 1.0f;          // seconds until an enemy shoots
    float hitFlash_ = 0.0f;                // seconds the ship is safe after a hit
    bool enteringName_ = false;
    std::string name_;
    int newRank_ = 0;
    std::string paStatus_;

    void enemiesShoot(float dt);
    void roundOver();
};
