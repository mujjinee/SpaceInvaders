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

    // 원본 과제 안내. 아래 함수들은 R4·R6 구현과 연결되어 있다.
    // EXTENSION: these two keys are already connected in main.cpp, but the
    // functions are EMPTY (see Game.cpp). Fill them in if you build R1 / R6.
    /* R6
     * 그리기 코드가 현재 조작 상태를 읽을 수 있도록 const 접근 함수를 제공한다.
     */
    /* HUD가 읽을 수 있도록 현재 자동 조작 상태를 const 함수로 반환한다. */
    bool agentOn() const { return agentOn_; }
    /* R4
     * HUD용 현재 레벨 조회와 N 입력에서 호출할 다음 레벨 함수다.
     */
    /* HUD가 표시할 현재 레벨 번호를 반환한다. */
    int level() const { return level_; }
    /* 자동 클리어와 N 키에서 함께 호출하는 레벨 전환 함수를 선언한다. */
    void nextLevel();     // key N:   R1, jump to the next level (demo key)
    /* R6
     * Tab 이벤트가 호출하는 함수다. 현재 조작 상태를 사람 또는 에이전트로 전환한다.
     */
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
    /* R4
     * 레벨의 기본 속도와 처음 생성된 적 수를 저장해 프레임마다 편대 속도를 계산한다.
     */
    /* 첫 레벨의 기본 편대 속도를 초기값으로 설정한다. */
    float levelSpeed_ = FLEET_SPEED;
    /* 기본 대형의 적 36마리를 첫 레벨의 시작 적 수로 저장한다. */
    int startingEnemies_ = 36;    // Used to count how many enemies have disappeared.
    /* R6
     * false로 시작하므로 처음에는 키보드로 조작한다.
     */
    /* false로 초기화해 게임을 처음 시작하면 키보드 입력을 사용하게 한다. */
    bool agentOn_ = false;              // R6: true when the computer has the controls.
    /* R4
     * 새 게임의 시작 레벨이다. 레벨 번호는 보스 등장 조건과 기본 속도에 쓰인다.
     */
    /* 첫 게임을 레벨 1에서 시작하도록 레벨 번호를 초기화한다. */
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

    /* R4
     * 현재 레벨에 맞는 편대와 속도를 구성한다. 재시작과 다음 레벨에서 공유한다.
     */
    /* 현재 레벨에 맞게 편대를 구성하는 내부 함수를 선언한다. */
    void buildLevel();
    void enemiesShoot(float dt);
    void roundOver();
};
