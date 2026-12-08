// =====================================================================
// PA4.hpp -- Round State and High Scores (PROVIDED, read-only)
//
// You implement the functions marked "PA4.cpp" in PA4.cpp.
// PA1 and PA2 (the released solutions) are included below and are
// read-only in this PA.
//
// Concepts: enum class and states, RAII -- objects clean up after
//           themselves (W8), operator overloading (W5), function templates
//           (W9), strings (W10), file input/output (W12).
// =====================================================================
#pragma once
#include "common.hpp"
#include "PA1.hpp"
#include "PA2.hpp"
#include <string>
#include <vector>

// ---------------------------------------------------------------------
// Status: the three states of a round. "enum class" gives a type with a
// fixed list of named values: write Status::Playing, Status::Won, ...
// ---------------------------------------------------------------------
enum class Status { Playing, Won, Lost };

// TODO 1. Decide the state of the round:
//   Lost    if lives <= 0, or enemies are left and lowestEnemyY >= PLAYER_Y
//           (the fleet has reached the ship);
//   Won     if no enemies are left;
//   Playing otherwise.
Status decideStatus(int lives, int enemiesLeft, float lowestEnemyY);   // PA4.cpp

// ---------------------------------------------------------------------
// Session: one round of the game. It OWNS the player, the two weapons and
// the fleet (composition: a Session "has a" Player, "has a" Fleet, ...).
// ---------------------------------------------------------------------
class Session {
public:
    // provided: the first round is set up when the Session is created
    Session() { fleet_.build(FORMATION, FORMATION_ROWS); }

    void reset();          // PA4.cpp  TODO 2: start a completely new round
    void updateStatus();   // PA4.cpp  TODO 3: re-check the state while Playing

    // provided: points count only while the round is being played
    void addScore(int points) { if (status_ == Status::Playing) score_ += points; }

    int score() const { return score_; }          // provided
    Status status() const { return status_; }     // provided

    // provided: access to the owned objects (write access for the game,
    // read access for drawing)
    Player& player() { return player_; }
    FireControl& fire() { return fire_; }
    Weapon& playerShots() { return playerShots_; }
    Weapon& enemyShots() { return enemyShots_; }
    Fleet& fleet() { return fleet_; }
    const Player& player() const { return player_; }
    const Weapon& playerShots() const { return playerShots_; }
    const Weapon& enemyShots() const { return enemyShots_; }
    const Fleet& fleet() const { return fleet_; }

private:
    Player player_;
    FireControl fire_;
    Weapon playerShots_;
    Weapon enemyShots_;
    Fleet fleet_;
    int score_ = 0;
    Status status_ = Status::Playing;
};

// ---------------------------------------------------------------------
// High scores: the best 5 results, kept in a text file like this:
//
//     KIM 1250
//     LEE 980
//     PAK 400
//
// One entry per line: a name (no spaces) and a score. Best score first.
// ---------------------------------------------------------------------
const int MAX_SCORES = 5;

struct ScoreEntry {
    std::string name;
    int score;
    bool operator>(ScoreEntry other) const;   // PA4.cpp  TODO 4
};

class HighScores {
public:
    void add(const std::string& name, int score);    // PA4.cpp  TODO 5
    int rankOf(int score) const;                     // PA4.cpp  provided
    bool load(const std::string& filename);          // PA4.cpp  TODO 6
    bool save(const std::string& filename) const;    // PA4.cpp  provided

    int count() const { return static_cast<int>(entries_.size()); }        // provided
    const std::vector<ScoreEntry>& entries() const { return entries_; }    // provided

private:
    std::vector<ScoreEntry> entries_;   // best first, at most MAX_SCORES entries
};
