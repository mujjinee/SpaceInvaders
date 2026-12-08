// PA2.cpp -- Enemies and the Fleet (released solution -- you may replace it with your own PA2.cpp)
#include "PA2.hpp"

// ===================== TODO 1: Enemy basics ===========================
Enemy::Enemy(float x, float y) {
    x_ = x;
    y_ = y;
    alive_ = true;
}

void Enemy::translate(float dx, float dy) {
    x_ = x_ + dx;
    y_ = y_ + dy;
}

Rect Enemy::bounds() const {
    return {x_, y_, ENEMY_W, ENEMY_H};
}

// ===================== TODO 2: Enemy virtual functions ================
int Enemy::points() const {
    return NORMAL_POINTS;
}

char Enemy::type() const {
    return 'N';
}

void Enemy::hit() {
    alive_ = false;
}

// ===================== TODO 3: RedEnemy ===============================
RedEnemy::RedEnemy(float x, float y) : Enemy(x, y) {}

int RedEnemy::points() const {
    return RED_POINTS;
}

char RedEnemy::type() const {
    return 'R';
}

// ===================== TODO 4: ArmoredEnemy ===========================
ArmoredEnemy::ArmoredEnemy(float x, float y) : Enemy(x, y) {
    armor_ = ARMOR_HITS;
}

int ArmoredEnemy::points() const {
    return ARMORED_POINTS;
}

char ArmoredEnemy::type() const {
    return 'A';
}

void ArmoredEnemy::hit() {
    armor_ = armor_ - 1;
    if (armor_ <= 0) Enemy::hit();
}

// ===================== TODO 5: Fleet::build ===========================
/* 편대 배치 문자열 배열과 읽을 행의 수를 받아 새 편대를 구성한다. */
void Fleet::build(const std::string layout[], int rows) {
    /* 기존 적 목록을 비운다. 벡터가 소유하던 적은 unique_ptr가 자동으로 정리한다. */
    enemies_.clear();
    /* 새 편대가 처음에는 오른쪽으로 이동하도록 방향을 +1로 설정한다. */
    direction_ = 1.0f;
    /* 배치도의 첫 행부터 rows개 행을 순서대로 확인한다. */
    for (int row = 0; row < rows; row++) {
        /* 현재 행의 문자열에서 각 열에 해당하는 문자를 하나씩 확인한다. */
        for (int col = 0; col < (int)layout[row].size(); col++) {
            /* 시작 x좌표에 열 번호와 열 간격의 곱을 더해 적의 가로 위치를 구한다. */
            float x = FLEET_LEFT + col * COLUMN_GAP;
            /* 시작 y좌표에 행 번호와 행 간격의 곱을 더해 적의 세로 위치를 구한다. */
            float y = FLEET_TOP + row * ROW_GAP;
            /* 현재 칸의 문자에 따라 생성할 적의 종류를 고른다. */
            switch (layout[row][col]) {
                /* R이면 해당 위치에 RedEnemy를 생성하고, 소유권을 편대 벡터에 넘긴다. */
                case 'R': enemies_.push_back(std::unique_ptr<Enemy>(new RedEnemy(x, y))); break;
                /* A이면 해당 위치에 ArmoredEnemy를 생성하고, 소유권을 편대 벡터에 넘긴다. */
                case 'A': enemies_.push_back(std::unique_ptr<Enemy>(new ArmoredEnemy(x, y))); break;
                /* N이면 해당 위치에 기본 Enemy를 생성하고, 소유권을 편대 벡터에 넘긴다. */
                case 'N': enemies_.push_back(std::unique_ptr<Enemy>(new Enemy(x, y))); break;
                /* 빈칸을 뜻하는 점이나 그 밖의 문자는 적을 생성하지 않는다. */
                default: break;
            /* 현재 칸의 적 종류 선택을 끝낸다. */
            }
        /* 현재 행의 모든 열을 확인했으면 열 반복을 끝낸다. */
        }
    /* 지정된 모든 행을 확인했으면 행 반복을 끝낸다. */
    }
/* 새 편대 구성을 마친다. */
}

// ===================== TODO 6: Fleet::update and lowestY ==============
// The whole fleet moves sideways together. When it touches a wall, it
// turns round and steps down -- like the classic arcade game.
// Steps 1 and 2 (the turn) are PROVIDED: read them. You write step 3.
void Fleet::update(float dt) {
    if (enemies_.empty() || dt <= 0.0f) return;

    // 1. PROVIDED: find the fleet's left edge and right edge
    //    (the minimum and maximum, as with an array).
    float left = enemies_[0]->x();
    /* R4
     * 첫 적의 실제 너비로 편대 오른쪽 경계의 초기값을 구한다.
     */
    /* 첫 적의 왼쪽 좌표에 실제 너비를 더해 오른쪽 경계 비교를 시작한다. */
    float right = enemies_[0]->x() + enemies_[0]->bounds().w;   // R4
    for (const std::unique_ptr<Enemy>& enemy : enemies_) {
        if (enemy->x() < left) left = enemy->x();
        /* R4
         * 각 적의 실제 오른쪽 끝을 비교한다. 보스도 일반 적과 같이 화면 경계에서 반전하고 하강한다.
         */
        /* 현재 적의 왼쪽 좌표에 가상 경계의 너비를 더한다. */
        const float enemyRight = enemy->x() + enemy->bounds().w;   // R4: use actual width.
        /* 현재 적이 더 오른쪽에 끝나면 편대의 오른쪽 끝을 갱신한다. */
        if (enemyRight > right) right = enemyRight;
    }

    // 2. PROVIDED: at a wall, turn round and move EVERY enemy down.
    bool atRightWall = direction_ > 0.0f && right >= WALL_RIGHT;
    bool atLeftWall = direction_ < 0.0f && left <= WALL_LEFT;
    if (atRightWall || atLeftWall) {
        direction_ = -direction_;
        for (std::unique_ptr<Enemy>& enemy : enemies_) {
            enemy->translate(0.0f, STEP_DOWN);
        }
    }

    // 3. TODO 6a
    for (std::unique_ptr<Enemy>& enemy : enemies_) {
        enemy->translate(direction_ * speed_ * dt, 0.0f);
    }
}

// ===================== PROVIDED: Fleet::removeDead (read it) ==========
void Fleet::removeDead() {
    for (int i = (int)enemies_.size() - 1; i >= 0; i--) {
        if (!enemies_[i]->alive()) {
            enemies_.erase(enemies_.begin() + i);
        }
    }
}

// ===================== TODO 6b: lowestY ===============================
float Fleet::lowestY() const {
    float lowest = 0.0f;
    for (const std::unique_ptr<Enemy>& enemy : enemies_) {
        /* R4
         * 적마다 실제 높이를 더해 아래쪽 끝을 구한다. 보스가 플레이어 높이까지 내려왔는지 판단할 때도 사용한다.
         */
        /* 적의 위쪽 좌표에 실제 높이를 더해 몸체 아래쪽 좌표를 계산한다. */
        const float bottom = enemy->y() + enemy->bounds().h;   // R4: use actual height.
        /* 현재 적의 아래쪽이 더 낮으면 편대의 최저 위치를 갱신한다. */
        if (bottom > lowest) lowest = bottom;
    }
    return lowest;
}
