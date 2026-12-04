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
#include <utility>   // std::move transfers a unique_ptr to its new owner.

namespace {
const float DIVE_INTERVAL = 4.0f;      // R2: seconds between dives.
const float DIVE_SPEED = 190.0f;      // R2: pixels per second down the screen.
const float POWER_UP_SPEED = 140.0f;  // R3: pixels per second down the screen.
const float POWER_UP_SIZE = 18.0f;    // R3: width and height in pixels.
const float ENEMY_FIRE_INTERVAL = 1.0f;    // an enemy shoots every 1.0 second
const float HIT_FLASH_TIME = 1.0f;         // after a hit the ship blinks and is safe
const float SPEED_UP_PER_LEVEL = 20.0f;  // R1: extra starting speed in pixels per second
const float SPEED_UP_PER_KILL = 3.0f;      // the fleet gets faster as it shrinks
// The high-score file sits next to CMakeLists.txt: CMake passes that folder
// in as GAME_FOLDER, so it does not matter from where the game is started.
#ifdef GAME_FOLDER
const std::string LEVEL_FILE = std::string(GAME_FOLDER) + "/levels.txt";  // R5
const std::string HIGH_SCORE_FILE = std::string(GAME_FOLDER) + "/highscores.txt";
#else
const std::string LEVEL_FILE = "levels.txt";  // R5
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

    // R6: give the rest of the frame the same Action shape as keyboard input.
    if (agentOn_) action = chooseAgentAction(session_);

    // R3: move items and count down the effect before choosing the shot delay.
    if (feature_ == 3) updatePowerUps(dt);

    // 1. Move the ship.                                              (PA1)
    player.move(action.move, dt);

    // 2. Shoot: the cooldown timer decides if a new shot is allowed. (PA1)
    session_.fire().update(dt);
    float cooldown = FIRE_COOLDOWN;
    if (rapidTime_ > 0.0f) cooldown = RAPID_COOLDOWN;  // R3
    if (action.shoot && session_.fire().tryShoot(cooldown)) {
        float shotX = player.x() + PLAYER_W / 2.0f - SHOT_W / 2.0f;
        playerShots.fire(shotX, PLAYER_Y - SHOT_H, true);
    }

    // 3. Move the fleet; the fewer enemies, the faster it goes.      (PA2)
    // R1/R4/R5: buildLevel picks the starting speed for this level.
    // Use the actual initial enemy count because R4/R5 can change the formation.
    const float fleetSpeed = levelSpeed_ + (startingEnemies_ - fleet.count()) * SPEED_UP_PER_KILL;
    fleet.setSpeed(fleetSpeed);
    fleet.update(dt);
    if (feature_ == 2) updateDiver(dt);  // R2: move the detached enemy on its own.

    // 4. Now and then a random enemy shoots.        (uses PA1 and PA2)
    enemiesShoot(dt);

    // 5. Move every shot.                                            (PA1)
    playerShots.updateAll(dt);
    enemyShots.updateAll(dt);

    // 6. Collisions.                                                 (PA3)
    cancelShots(playerShots.shots(), enemyShots.shots());
    // R3: every new explosion from this call marks one destroyed enemy.
    const auto firstNewExplosion = explosions_.size();
    int points = handlePlayerShots(playerShots.shots(), fleet, explosions_);
    if (feature_ == 3) {
        for (auto i = firstNewExplosion; i < explosions_.size(); ++i) {
            // Each destroyed enemy has a one-in-four chance of dropping an item.
            if (std::rand() % 4 == 0) {
                const Explosion& explosion = explosions_[i];
                const float x = explosion.x() + (ENEMY_W - POWER_UP_SIZE) / 2.0f;
                const float y = explosion.y() + ENEMY_H;
                powerUps_.push_back({{x, y, POWER_UP_SIZE, POWER_UP_SIZE}});
            }
        }
    }

    // R2: after leaving the fleet, the diver needs its own shot collision check.
    if (divingEnemy_) {
        for (Projectile& shot : playerShots.shots()) {
            if (!shot.alive() || !overlaps(shot.bounds(), divingEnemy_->bounds())) continue;

            shot.destroy();
            points += divingEnemy_->points();
            explosions_.emplace_back(divingEnemy_->x(), divingEnemy_->y());
            divingEnemy_.reset();
            break;
        }
    }
    session_.addScore(points);                                       // (PA4)
    if (hitFlash_ > 0.0f) {
        hitFlash_ -= dt;            // still blinking: enemy shots pass through
    } else if (divingEnemy_ && overlaps(divingEnemy_->bounds(), player.bounds())) {
        // R2: remove the diver after contact so it can only take one life.
        player.takeDamage();
        divingEnemy_.reset();
        hitFlash_ = HIT_FLASH_TIME;
    } else if (handleEnemyShots(enemyShots.shots(), player)) {
        hitFlash_ = HIT_FLASH_TIME;
    }

    // 7. Clean up: destroyed enemies (PA2), dead shots and explosions (PA3).
    fleet.removeDead();
    removeAllDead(playerShots.shots(), enemyShots.shots(), explosions_);

    // 8. Has the round been won or lost?                             (PA4)
    // R1: rebuild the fleet before PA4 can mark an empty fleet as a win.
    // Check lives too so a fatal hit on the same frame still ends the run.
    if (levelsEnabled() && fleet.count() == 0 && player.isAlive()) {
        nextLevel();
    }
    // R2: a diver outside the fleet still counts as an enemy for winning.
    if (fleet.count() == 0 && divingEnemy_ && player.isAlive()) return;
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
    const Rect area = shooter.bounds();
    const float shotX = area.x + (area.w - SHOT_W) / 2.0f;
    const float shotY = area.y + area.h;

    // R4: at half HP the boss fires three separate columns more often.
    const BossEnemy* boss = dynamic_cast<const BossEnemy*>(&shooter);
    if (boss != nullptr && boss->angry()) {
        enemyFireTimer_ = 0.55f;
        session_.enemyShots().fire(shotX - 38.0f, shotY, false);
        session_.enemyShots().fire(shotX + 38.0f, shotY, false);
    }
    session_.enemyShots().fire(shotX, shotY, false);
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
    level_ = 1;                   // R1: R starts the selected mode from level 1.
    divingEnemy_.reset();
    diveTimer_ = DIVE_INTERVAL;
    powerUps_.clear();
    rapidTime_ = 0.0f;
    buildLevel();
    explosions_.clear();
    enemyFireTimer_ = 1.0f;
    hitFlash_ = 0.0f;
}

void Game::testHit() {
    if (session_.status() == Status::Playing) session_.player().takeDamage();   // PA1
}

// Opening the menu does not change the game. Confirming a different feature starts a new run.
void Game::selectFeature(int feature) {
    if (enteringName_ || feature < 1 || feature > 6) return;
    if (feature_ == feature) {
        // R6: selecting it again from the menu also enables automatic play.
        if (feature_ == 6) agentOn_ = true;
        return;
    }

    feature_ = feature;
    agentOn_ = feature_ == 6;
    restart();
}

void Game::buildLevel() {
    Fleet& fleet = session_.fleet();
    levelSpeed_ = FLEET_SPEED;
    if (levelsEnabled()) levelSpeed_ += (level_ - 1) * SPEED_UP_PER_LEVEL;

    LevelSettings settings;
    if (feature_ == 5 && readLevelSettings(LEVEL_FILE, level_, settings)) {
        // R5: the file gives the exact starting speed and formation for this level.
        levelSpeed_ = settings.speed;
        fleet.build(settings.rows.data(), static_cast<int>(settings.rows.size()));
    } else if (feature_ == 4 && level_ % 3 == 0) {
        // R4: every third level is a boss round, with one enemy in the fleet.

        // Build an empty formation to reset the fleet's movement direction.
        fleet.build(FORMATION, 0);
        fleet.enemies().push_back(std::make_unique<BossEnemy>((WIDTH - 136.0f) / 2.0f, FLEET_TOP));
    } else {
        fleet.build(FORMATION, FORMATION_ROWS);
    }

    if (feature_ == 2) {
        // Replace three enemies in the lowest row at the start of the round.
        // They move like other fleet members until the dive timer picks them.
        const int last = fleet.count() - 1;
        for (int index = last - 6; index <= last; index += 3) {
            const float x = fleet.enemies()[index]->x();
            const float y = fleet.enemies()[index]->y();
            fleet.enemies()[index] = std::make_unique<DiverEnemy>(x, y);
        }
    }

    startingEnemies_ = fleet.count();
    fleet.setSpeed(levelSpeed_);
}

void Game::updateDiver(float dt) {
    if (divingEnemy_) {
        // x stays the same throughout the dive.
        divingEnemy_->translate(0.0f, DIVE_SPEED * dt);
        if (divingEnemy_->y() >= HEIGHT) divingEnemy_.reset();
        return;
    }

    diveTimer_ -= dt;
    if (diveTimer_ > 0.0f) return;
    diveTimer_ = DIVE_INTERVAL;

    auto& enemies = session_.fleet().enemies();
    for (auto position = enemies.begin(); position != enemies.end(); ++position) {
        if ((*position)->type() != 'D') continue;

        // Transfer the enemy so the fleet no longer moves it sideways.
        divingEnemy_ = std::move(*position);
        enemies.erase(position);
        break;
    }
}

void Game::updatePowerUps(float dt) {
    rapidTime_ -= dt;
    if (rapidTime_ < 0.0f) rapidTime_ = 0.0f;

    // Walk backward so erasing an item cannot skip an earlier item.
    for (int index = static_cast<int>(powerUps_.size()) - 1; index >= 0; --index) {
        Rect& area = powerUps_[index].area;
        area.y += POWER_UP_SPEED * dt;
        const bool caught = overlaps(area, session_.player().bounds());
        if (caught) {
            // Refresh to five seconds. Never add time or multiply the fire rate.
            rapidTime_ = RAPID_FIRE_TIME;
        }
        if (caught || area.y >= HEIGHT) {
            powerUps_.erase(powerUps_.begin() + index);
        }
    }
}

// R1: the same function handles a fleet clear and the N key.
void Game::nextLevel() {
    if (!levelsEnabled() || session_.status() != Status::Playing) return;
    if (!session_.player().isAlive()) return;

    ++level_;

    // Rebuild just the fleet. Keep the existing player and score in Session.
    buildLevel();

    // Clear objects and timers that belonged to the previous fleet.
    session_.playerShots().shots().clear();
    session_.enemyShots().shots().clear();
    session_.fire() = FireControl();
    explosions_.clear();
    enemyFireTimer_ = ENEMY_FIRE_INTERVAL;
    hitFlash_ = 0.0f;
}

// R6: F5 selects this mode. Tab switches who controls the ship within the mode.
void Game::toggleAgent() {
    if (feature_ == 6) agentOn_ = !agentOn_;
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
