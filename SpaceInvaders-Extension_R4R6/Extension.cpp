// =====================================================================
// Extension.cpp -- YOUR feature requests go here            (YOUR FILE)
//
// The code of everything you declared in Extension.hpp.
// Plain C++, no SFML: like your PAs.
// =====================================================================
#include "Extension.hpp"


/* R6
 * 목표의 가로 거리를 비교할 때 사용하는 std::abs()를 가져온다.
 */
/* std::abs() 선언을 가져와 좌우 거리의 절댓값을 비교한다. */
#include <cmath>

/* R4
 * 일반 적의 좌표를 그대로 쓰고 보스의 실제 크기인 136×56을 반환한다.
 * 편대 벽 판정, 탄환 충돌, 발사 위치와 화면 표시가 같은 경계를 사용한다.
 */
/* 보스 경계를 반환하는 함수를 정의한다. const이므로 보스의 상태를 바꾸지 않는다. */
Rect BossEnemy::bounds() const {
    /* 상속받은 왼쪽 위 좌표에 보스의 너비 136, 높이 56을 붙여 Rect로 반환한다. */
    return {x(), y(), 136.0f, 56.0f};
/* 보스 경계 함수의 끝이다. */
}

/* R4
 * 탄환 한 발마다 HP를 1 줄인다. HP가 0이면 부모의 hit()로 생존 상태를 끄므로
 * 공통 충돌 처리에서 격파 점수와 폭발을 한 번만 처리한다.
 */
/* 보스가 탄환 한 발에 맞았을 때 실행되는 함수를 정의한다. */
void BossEnemy::hit() {
    /* 이미 HP가 0이면 다시 맞아도 처리하지 않고 반환한다. */
    if (hp_ == 0) return;

    /* 현재 HP에서 1을 뺀다. */
    --hp_;
    // Enemy::hit marks the enemy dead. Wait until the boss runs out of HP.
    /* 이번 피격으로 HP가 0이 되면 부모 함수를 직접 호출해 생존 상태를 끈다. */
    if (hp_ == 0) Enemy::hit();
/* 보스 피격 함수의 끝이다. */
}

/* R6
 * 세션을 읽어서 키보드 입력과 같은 형식의 Action을 돌려준다.
 * 이 함수는 좌표와 발사 상태를 직접 바꾸지 않는다.
 */
/* 세션을 읽기 전용 참조로 받아 이번 프레임에 적용할 Action을 구한다. */
Action chooseAgentAction(const Session& session) {
    /* 기본값인 정지와 발사 없음으로 이번 프레임의 동작을 초기화한다. */
    Action action;
    /* 아직 선택한 적이 없음을 나타내기 위해 목표 포인터를 nullptr로 둔다. */
    const Enemy* target = nullptr;
    /* 플레이어 왼쪽 좌표에 너비의 절반을 더해 가로 중심을 구한다. */
    const float shipCenter = session.player().x() + PLAYER_W / 2.0f;

    /* R6
     * 살아 있는 적 중 화면에서 가장 아래에 있는 적을 우선한다.
     * 같은 높이면 우주선과의 가로 거리를 비교한다. 가상 bounds()의 실제 너비로 보스 중심도 구한다.
     * get()으로 얻은 포인터는 이번 호출에서만 사용하고 편대가 소유권을 유지한다.
     */
    // Aim at an enemy in the lowest row. Within that row, prefer a nearby enemy.
    /* 편대의 스마트 포인터를 참조로 하나씩 읽는다. 소유권은 편대에 남는다. */
    for (const auto& enemy : session.fleet().enemies()) {
        /* 죽은 적은 목표가 될 수 없으므로 다음 원소로 넘어간다. */
        if (!enemy->alive()) continue;
        /* 적의 왼쪽 좌표에 실제 너비의 절반을 더해 일반 적과 보스의 중심을 구한다. */
        const float center = enemy->x() + enemy->bounds().w / 2.0f;
        /* 첫 후보이거나 현재 목표보다 화면 아래에 있으면 목표 교체 조건을 만족한다. */
        if (target == nullptr || enemy->y() > target->y() ||
            /* 높이가 같으면 다음 줄의 가로 거리 조건도 확인한다. */
            (enemy->y() == target->y() &&
             /* 플레이어 중심에 더 가까운 후보만 선택한다. 거리가 같으면 기존 목표를 유지한다. */
             std::abs(center - shipCenter) < std::abs(target->x() + target->bounds().w / 2.0f - shipCenter))) {
            /* 선택한 적을 가리키는 비소유 포인터를 저장한다. */
            target = enemy.get();
        /* 이번 후보를 새 목표로 선택하는 분기를 닫는다. */
        }
    /* 편대의 적을 한 번씩 확인하는 반복문을 닫는다. */
    }
    /* R6
     * 목표가 없을 때는 Action의 기본값인 정지와 발사 없음으로 반환한다.
     */
    /* 살아 있는 적이 없으면 그대로 정지와 발사 없음을 반환한다. */
    if (target == nullptr) return action;

    /* R6
     * 차이가 12픽셀을 넘으면 목표 방향으로 이동한다. 이 범위 안에서는 좌우 떨림을 줄이기 위해
     * 정지한다. 목표가 있으면 이동 중에도 발사를 요청하고 실제 발사 간격은 기존 코드가 처리한다.
     */
    /* 목표의 가로 중심에서 플레이어 중심을 빼 왼쪽인지 오른쪽인지 구한다. */
    const float difference = target->x() + target->bounds().w / 2.0f - shipCenter;
    // Leave a small gap where the ship can stop instead of jittering left and right.
    /* 목표가 왼쪽으로 12픽셀보다 더 멀면 왼쪽 이동을 요청한다. */
    if (difference < -12.0f) action.move = -1;
    /* 목표가 오른쪽으로 12픽셀보다 더 멀면 오른쪽 이동을 요청한다. */
    if (difference > 12.0f) action.move = 1;
    /* 목표가 있으면 정지 중이든 이동 중이든 발사를 요청한다. */
    action.shoot = true;
    /* 결정한 이동 방향과 발사 요청을 게임 갱신 코드로 돌려준다. */
    return action;
/* 에이전트의 프레임 입력 결정 함수의 끝이다. */
}
