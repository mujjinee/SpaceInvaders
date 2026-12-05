// =====================================================================
// Game.cpp -- connects your PA objects into one game   (PROVIDED)
//
// WEEK 13 version (PA1-PA4). Read update() below: it is the heart of the
// game. Every frame (60 times a second) it calls YOUR functions in a
// fixed order. Comments say which PA each call comes from.
//
// You do not need to change this file for PA1-PA4. For the final
// extension, look for the comments marked EXTENSION.
// =====================================================================
#include "Game.hpp"
#include <cstdlib>   // std::rand

namespace {
const float ENEMY_FIRE_INTERVAL = 1.0f;    // an enemy shoots every 1.0 second
const float HIT_FLASH_TIME = 1.0f;         // after a hit the ship blinks and is safe
const float SPEED_UP_PER_KILL = 3.0f;      // the fleet gets faster as it shrinks
// The high-score file sits next to CMakeLists.txt: CMake passes that folder
// in as GAME_FOLDER, so it does not matter from where the game is started.
#ifdef GAME_FOLDER
const std::string HIGH_SCORE_FILE = std::string(GAME_FOLDER) + "/highscores.txt";
#else
const std::string HIGH_SCORE_FILE = "highscores.txt";   // next to where you run the game
#endif
const int MAX_NAME_LENGTH = 3;

// Which PAs look done? (The game still runs if some are not.)
bool pa1Done() {
    Player test;
    return test.lives() == START_LIVES && test.x() > 374.0f && test.x() < 376.0f;
}
bool pa2Done() {
    Fleet test;
    test.build(FORMATION, FORMATION_ROWS);
    return test.count() == 36;
}
bool pa3Done() {
    return overlaps({0.0f, 0.0f, 10.0f, 10.0f}, {5.0f, 5.0f, 10.0f, 10.0f})
        && !overlaps({0.0f, 0.0f, 10.0f, 10.0f}, {10.0f, 0.0f, 5.0f, 5.0f});
}
bool pa4Done() {
    return decideStatus(0, 5, 0.0f) == Status::Lost && decideStatus(3, 0, 0.0f) == Status::Won;
}
std::string mark(bool done) { return done ? "OK" : "--"; }
}  // namespace

Game::Game() {
    highScores_.load(HIGH_SCORE_FILE);   // PA4 (returns false the first time: no file yet)
    paStatus_ = "PA1 " + mark(pa1Done()) + " PA2 " + mark(pa2Done())
              + " PA3 " + mark(pa3Done()) + " PA4 " + mark(pa4Done());
}

void Game::update(Action action, float dt) {
    // Explosions keep fading even after the round is over.
    for (Explosion& explosion : explosions_) explosion.update(dt);   // PA3

    // Won or Lost: nothing else moves until R starts a new round.
    if (session_.status() != Status::Playing) {
        removeAllDead(session_.playerShots().shots(), session_.enemyShots().shots(), explosions_);
        return;
    }

    Player& player = session_.player();
    Fleet& fleet = session_.fleet();
    Weapon& playerShots = session_.playerShots();
    Weapon& enemyShots = session_.enemyShots();

    // EXTENSION (agent mode): replace "action" here by the Action your
    // agent decides from the game state, e.g.  action = agent.decide(session_);

    // 1. Move the ship.                                              (PA1)
    player.move(action.move, dt);

    // 2. Shoot: the cooldown timer decides if a new shot is allowed. (PA1)
    //    EXTENSION (power-up): e.g. a shorter cooldown while it is active.
    session_.fire().update(dt);
    if (action.shoot && session_.fire().tryShoot()) {
        float shotX = player.x() + PLAYER_W / 2.0f - SHOT_W / 2.0f;
        playerShots.fire(shotX, PLAYER_Y - SHOT_H, true);
    }

    // 3. Move the fleet; the fewer enemies, the faster it goes.      (PA2)
    fleet.setSpeed(FLEET_SPEED + (36 - fleet.count()) * SPEED_UP_PER_KILL);
    fleet.update(dt);

    // 4. Now and then a random enemy shoots.        (uses PA1 and PA2)
    enemiesShoot(dt);

    // 5. Move every shot.                                            (PA1)
    playerShots.updateAll(dt);
    enemyShots.updateAll(dt);

    // 6. Collisions.                                                 (PA3)
    cancelShots(playerShots.shots(), enemyShots.shots());
    int points = handlePlayerShots(playerShots.shots(), fleet, explosions_);
    session_.addScore(points);                                       // (PA4)
    if (hitFlash_ > 0.0f) {
        hitFlash_ -= dt;            // still blinking: enemy shots pass through
    } else if (handleEnemyShots(enemyShots.shots(), player)) {
        hitFlash_ = HIT_FLASH_TIME;
    }

    // 7. Clean up: destroyed enemies (PA2), dead shots and explosions (PA3).
    fleet.removeDead();
    removeAllDead(playerShots.shots(), enemyShots.shots(), explosions_);

    // 8. Has the round been won or lost?                             (PA4)
    //    EXTENSION (levels): when the status becomes Won, you could start
    //    the next level here instead of ending the game.
    session_.updateStatus();
    if (session_.status() != Status::Playing) roundOver();
}

void Game::enemiesShoot(float dt) {
    Fleet& fleet = session_.fleet();
    enemyFireTimer_ -= dt;
    if (enemyFireTimer_ > 0.0f || fleet.count() == 0) return;
    enemyFireTimer_ = ENEMY_FIRE_INTERVAL;

    // pick a random enemy; it shoots from the middle of its bottom edge
    const Enemy& shooter = *fleet.enemies()[std::rand() % fleet.count()];
    float shotX = shooter.x() + ENEMY_W / 2.0f - SHOT_W / 2.0f;
    session_.enemyShots().fire(shotX, shooter.y() + ENEMY_H, false);
}

void Game::roundOver() {
    // A top-5 score? Then ask for a name (PA4 rankOf).
    newRank_ = highScores_.rankOf(session_.score());
    if (newRank_ > 0 && session_.score() > 0) {
        enteringName_ = true;
        name_ = "";
    }
}

void Game::typeLetter(char letter) {
    if (!enteringName_ || (int)name_.size() >= MAX_NAME_LENGTH) return;
    if (letter >= 'a' && letter <= 'z') letter = letter - 'a' + 'A';
    bool ok = (letter >= 'A' && letter <= 'Z') || (letter >= '0' && letter <= '9');
    if (ok) name_ += letter;
}

void Game::eraseLetter() {
    if (enteringName_ && !name_.empty()) name_.pop_back();
}

void Game::confirmName() {
    if (!enteringName_) return;
    if (name_.empty()) name_ = "YOU";
    highScores_.add(name_, session_.score());   // PA4
    highScores_.save(HIGH_SCORE_FILE);          // PA4
    enteringName_ = false;
}

void Game::restart() {
    if (enteringName_) return;    // finish typing the name first
    session_.reset();             // PA4
    explosions_.clear();
    enemyFireTimer_ = 1.0f;
    hitFlash_ = 0.0f;
}

void Game::testHit() {
    if (session_.status() == Status::Playing) session_.player().takeDamage();   // PA1
}

// EXTENSION (R1, demo key N): start the next level here.
// Empty for now, so the key N does nothing.
void Game::nextLevel() {
}

// EXTENSION (R6, key Tab): switch your agent on or off here.
// Empty for now, so the key Tab does nothing.
void Game::toggleAgent() {
}

int Game::best() const {
    int best = session_.score();
    if (highScores_.count() > 0 && highScores_.entries()[0].score > best) {
        best = highScores_.entries()[0].score;
    }
    return best;
}

bool Game::shipVisible() const {
    if (hitFlash_ <= 0.0f) return true;
    return static_cast<int>(hitFlash_ * 12.0f) % 2 == 0;   // blink 6 times a second
}
