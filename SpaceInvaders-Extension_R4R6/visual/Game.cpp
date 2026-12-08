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
/* R4
 * R4의 연속 레벨에서 기본 편대 속도를 레벨당 20픽셀/초씩 높인다.
 */
/* 레벨이 하나 올라갈 때 기본 편대 속도에 더할 값인 초당 20픽셀을 정한다. */
const float SPEED_UP_PER_LEVEL = 20.0f;  // R1: extra starting speed in pixels per second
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
    /* R6
     * 자동 조작 중에는 키보드 Action을 에이전트의 결정으로 바꾼다.
     * 이후 기존 플레이어 이동 범위와 발사 대기 시간 처리를 그대로 공유한다.
     */
    // R6: give the rest of the frame the same Action shape as keyboard input.
    /* R6이 켜진 프레임에는 키보드 Action을 에이전트가 반환한 Action으로 바꾼다. */
    if (agentOn_) action = chooseAgentAction(session_);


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
    /* R4
     * 레벨 기본 속도에 이번 레벨에서 격파한 적 수만큼 가속을 더한다.
     * 시작 적 수를 기록하므로 보스가 한 마리만 있는 레벨에서도 처치 수가 정확하다.
     */
    // R4: buildLevel picks the starting speed for this level.
    // Use the actual initial enemy count because R4 can change the formation.
    /* 시작 적 수에서 현재 적 수를 빼 격파 수를 구하고, 해당 가속을 레벨 기본 속도에 더한다. */
    const float fleetSpeed = levelSpeed_ + (startingEnemies_ - fleet.count()) * SPEED_UP_PER_KILL;
    /* 방금 계산한 속도를 편대에 전달해 이번 프레임 이동에 사용한다. */
    fleet.setSpeed(fleetSpeed);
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
    /* R4
     * 빈 편대를 곧바로 승리로 판정하기 전에 다음 레벨을 만든다.
     * 같은 프레임에 마지막 목숨도 잃었다면 레벨을 넘기지 않고 기존 패배 판정으로 진행한다.
     */
    // R1: rebuild the fleet before PA4 can mark an empty fleet as a win.
    // Check lives too so a fatal hit on the same frame still ends the run.
    /* 적이 모두 사라졌고 플레이어에게 목숨이 남아 있는지 확인한다. */
    if (fleet.count() == 0 && player.isAlive()) {
        /* 클리어 조건을 충족했으므로 다음 레벨을 구성한다. */
        nextLevel();
    /* 자동 레벨 진행 분기를 닫고 기존 승패 판정으로 이어진다. */
    }
    session_.updateStatus();
    if (session_.status() != Status::Playing) roundOver();
}

void Game::enemiesShoot(float dt) {
    Fleet& fleet = session_.fleet();
    enemyFireTimer_ -= dt;
    if (enemyFireTimer_ > 0.0f || fleet.count() == 0) return;
    // pick a random enemy; it shoots from the middle of its bottom edge
    const Enemy& shooter = *fleet.enemies()[std::rand() % fleet.count()];
    /* R4
     * 발사자의 실제 경계로 몸체 아래 중앙을 구한다. 기본 발사는 중앙 한 발이고,
     * 가상 shotCount()가 3이면 좌우 38픽셀에 탄환 두 발을 추가한다.
     * 다음 발사까지의 시간은 가상 fireInterval()로 정한다.
     */
    /* 선택된 발사자의 실제 경계를 값으로 받아 보스의 크기도 반영한다. */
    const Rect area = shooter.bounds();
    /* 발사자의 너비에서 탄환 너비를 뺀 뒤 절반을 더해 탄환 중앙을 발사자 중앙에 맞춘다. */
    const float shotX = area.x + (area.w - SHOT_W) / 2.0f;
    /* 사각형의 위쪽 좌표에 높이를 더해 몸체 바로 아래를 발사 높이로 정한다. */
    const float shotY = area.y + area.h;

    /* 발사자의 가상 함수로 다음 발사까지 기다릴 시간을 가져온다. */
    enemyFireTimer_ = shooter.fireInterval();
    /* 현재 적이 세 발을 발사하는 상태인지 확인한다. */
    if (shooter.shotCount() == 3) {
        /* 중앙 발사점에서 38픽셀 왼쪽에 아래로 향하는 적 탄환을 만든다. */
        session_.enemyShots().fire(shotX - 38.0f, shotY, false);
        /* 중앙 발사점에서 38픽셀 오른쪽에 아래로 향하는 적 탄환을 만든다. */
        session_.enemyShots().fire(shotX + 38.0f, shotY, false);
    /* 양옆의 탄환을 추가하는 분기를 닫는다. */
    }
    /* 기본과 강화 상태 모두에서 중앙 탄환 한 발을 만든다. */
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
    /* R4
     * 전체 재시작에서는 레벨 1로 돌아가고 그 레벨의 편대와 시작 속도를 다시 설정한다.
     */
    /* 전체 재시작이므로 레벨 번호를 1로 되돌린다. */
    level_ = 1;                   // R4: restart at level 1.
    /* 레벨 1에 맞는 편대, 속도, 시작 적 수를 다시 준비한다. */
    buildLevel();
    explosions_.clear();
    enemyFireTimer_ = 1.0f;
    hitFlash_ = 0.0f;
}

void Game::testHit() {
    if (session_.status() == Status::Playing) session_.player().takeDamage();   // PA1
}

/* R4
 * 레벨 번호의 나머지가 0이면 편대를 비우고 보스 한 마리를 추가한다.
 * 비우는 과정에서 편대 방향이 초기화되고, 편대의 스마트 포인터가 새 보스를 소유한다.
 * 다른 레벨에서는 기본 편대를 만들고 시작 적 수와 기본 속도를 기록한다.
 */
/* 현재 레벨 번호에 맞는 편대를 구성하는 함수를 정의한다. */
void Game::buildLevel() {
    /* 세션이 소유한 편대를 참조로 가져온다. 복사 없이 같은 편대에 적을 배치한다. */
    Fleet& fleet = session_.fleet();
    /* 레벨 1은 기본 속도를 쓰고, 그 이후에는 지난 레벨 수에 레벨당 증가량을 곱해 더한다. */
    levelSpeed_ = FLEET_SPEED + (level_ - 1) * SPEED_UP_PER_LEVEL;

    /* 레벨 번호를 3으로 나눈 나머지가 0일 때 보스 레벨을 만든다. */
    if (level_ % 3 == 0) {
        // R4: every third level is a boss round, with one enemy in the fleet.

        // Build an empty formation to reset the fleet's movement direction.
        /* 행 수 0으로 기존 적을 모두 비우고 편대의 이동 방향을 초기화한다. */
        fleet.build(FORMATION, 0);
        /* 보스 한 마리를 화면 중앙에 생성하고 편대의 스마트 포인터 목록에 넣어 소유권을 넘긴다. */
        fleet.enemies().push_back(std::make_unique<BossEnemy>((WIDTH - 136.0f) / 2.0f, FLEET_TOP));
    /* 3의 배수에 해당하지 않는 레벨의 편대 구성을 시작한다. */
    } else {
        /* 기본 대형의 행을 읽어 일반 적 편대를 만든다. */
        fleet.build(FORMATION, FORMATION_ROWS);
    /* 보스와 일반 편대 중 어느 쪽을 만들지 결정하는 분기를 닫는다. */
    }

    /* 현재 편대 크기를 이번 레벨의 시작 적 수로 기록한다. */
    startingEnemies_ = fleet.count();
    /* 구성한 편대에 이번 레벨의 기본 속도를 설정한다. */
    fleet.setSpeed(levelSpeed_);
/* 현재 레벨의 편대를 준비하는 함수의 끝이다. */
}

// 원본 과제 안내. 아래 구현에서 N 키가 동작한다.
// EXTENSION (R1, demo key N): start the next level here.
// Empty for now, so the key N does nothing.
/* R4
 * N 입력과 편대 전멸이 같은 레벨 전환을 사용한다. 플레이 중이고 목숨이 있을 때만 진행하며,
 * 기존 세션의 플레이어와 점수는 유지하고 이전 편대의 탄환, 폭발, 타이머를 초기화한다.
 */
// R1: the same function handles a fleet clear and the N key.
void Game::nextLevel() {
    /* 게임이 진행 중일 때만 레벨을 넘기고, 종료 상태에서는 바로 반환한다. */
    if (session_.status() != Status::Playing) return;
    /* 플레이어가 마지막 목숨을 잃은 상태에서는 다음 레벨로 넘어가지 않는다. */
    if (!session_.player().isAlive()) return;

    /* 다음 레벨을 준비하기 위해 번호를 1 증가시킨다. */
    ++level_;

    // Rebuild just the fleet. Keep the existing player and score in Session.
    /* 새 레벨 번호를 기준으로 편대와 기본 이동 속도를 만든다. */
    buildLevel();

    // Clear objects and timers that belonged to the previous fleet.
    /* 이전 레벨의 플레이어 탄환을 모두 지운다. */
    session_.playerShots().shots().clear();
    /* 이전 레벨의 적 탄환을 모두 지운다. */
    session_.enemyShots().shots().clear();
    /* fire()가 반환하는 수정 가능한 FireControl&에 기본 상태의 임시 객체를 대입해 남은 발사 대기 시간을 0.0f로 초기화한다. */
    session_.fire() = FireControl();
    /* 이전 레벨에서 그리던 폭발을 모두 지운다. */
    explosions_.clear();
    /* 새 레벨에서 적이 다시 기본 발사 간격을 기다리도록 타이머를 설정한다. */
    enemyFireTimer_ = ENEMY_FIRE_INTERVAL;
    /* 이전 레벨에서 남은 플레이어 피격 보호 시간을 초기화한다. */
    hitFlash_ = 0.0f;
}

// 원본 과제 안내. 아래 구현에서 Tab 키가 동작한다.
// EXTENSION (R6, key Tab): switch your agent on or off here.
// Empty for now, so the key Tab does nothing.
/* R6
 * Tab은 현재 조작 상태만 반대로 바꾼다. 세션을 재시작하지 않아 레벨, 점수, 목숨이 유지된다.
 */
// R6: Tab switches the controls without restarting the level.
void Game::toggleAgent() {
    /* 논리 부정으로 자동 조작 여부를 뒤집고 다른 게임 상태는 유지한다. */
    agentOn_ = !agentOn_;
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
