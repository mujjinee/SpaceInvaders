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


/* R4
 * Enemy를 상속해 위치와 생존 상태를 공유한다. override로 보스 전용 크기, 피격, 점수와
 * 공격 패턴을 제공하므로 기존 편대와 충돌 처리에서 Enemy로 다룰 수 있다.
 */
// R4: The boss shares the fleet's movement and collision code.
// It supplies its own hit box and takes several hits to destroy.
/* 공개 상속으로 보스를 Enemy로도 사용할 수 있게 한다. */
class BossEnemy : public Enemy {
/* 다른 클래스에서 사용할 수 있는 생성자와 함수들을 선언한다. */
public:
    /* 초기화 목록에서 부모 생성자를 호출해 보스의 시작 좌표와 생존 상태를 설정한다. */
    BossEnemy(float x, float y) : Enemy(x, y) {}
    /* 그리기 코드에서 보스를 구별할 수 있도록 타입 문자 B를 반환한다. */
    char type() const override { return 'B'; }
    /* 부모의 가상 경계 함수를 재정의해 보스의 실제 크기를 제공한다. */
    Rect bounds() const override;
    /* 부모의 가상 피격 함수를 재정의해 여러 발을 맞아야 격파되도록 한다. */
    void hit() override;
    /* 공통 점수 처리에서 보스 격파 점수로 200을 읽을 수 있게 한다. */
    int points() const override { return 200; }
    /* R4
     * HP가 최대치의 절반 이하이면 세 발과 0.55초 간격을 사용한다.
     * 기본 공격은 한 발과 Enemy의 발사 간격을 사용한다.
     */
    /* 강화 상태면 세 발, 기본 상태면 한 발을 반환한다. */
    int shotCount() const override { return angry() ? 3 : 1; }
    /* 강화 상태에서는 0.55초, 기본 상태에서는 일반 적의 발사 간격을 사용한다. */
    float fireInterval() const override { return angry() ? 0.55f : Enemy::fireInterval(); }
    /* HP 막대와 숫자에 사용할 현재 체력을 반환한다. */
    int hp() const override { return hp_; }
    /* HP 비율을 계산할 때 기준으로 삼을 최대 체력을 반환한다. */
    int maxHp() const override { return MAX_HP; }
    /* 정수 나눗셈으로 최대 HP의 절반을 구하고 현재 HP가 그 이하인지 확인한다. */
    bool angry() const override { return hp_ <= MAX_HP / 2; }

/* 보스의 내부 HP 데이터에 대한 외부의 직접 접근을 막는다. */
private:
    /* R4
     * 최대 HP는 모든 보스에 공통인 상수다. 현재 HP는 각 객체가 별도로 보관한다.
     */
    /* 모든 보스가 공유하는 최대 HP를 컴파일 시간 상수 12로 지정한다. */
    static constexpr int MAX_HP = 12;
    /* 보스 객체마다 현재 HP를 따로 보관하고 최대 HP로 시작한다. */
    int hp_ = MAX_HP;
/* BossEnemy 클래스 선언의 끝이다. */
};

/* R6
 * 게임 상태를 const 참조로 읽고 이번 프레임의 이동과 발사 요청을 반환한다.
 */
// R6: Use the same Action as keyboard input so movement and firing stay shared.
/* 세션을 읽어 이동과 발사 요청을 반환하는 에이전트 함수를 선언한다. */
Action chooseAgentAction(const Session& session);
