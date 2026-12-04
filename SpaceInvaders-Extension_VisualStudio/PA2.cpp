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
void Fleet::build(const std::string layout[], int rows) {
    enemies_.clear();
    direction_ = 1.0f;
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < (int)layout[row].size(); col++) {
            float x = FLEET_LEFT + col * COLUMN_GAP;
            float y = FLEET_TOP + row * ROW_GAP;
            switch (layout[row][col]) {
                case 'R': enemies_.push_back(std::unique_ptr<Enemy>(new RedEnemy(x, y))); break;
                case 'A': enemies_.push_back(std::unique_ptr<Enemy>(new ArmoredEnemy(x, y))); break;
                case 'N': enemies_.push_back(std::unique_ptr<Enemy>(new Enemy(x, y))); break;
                default: break;
            }
        }
    }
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
    float right = enemies_[0]->x() + enemies_[0]->bounds().w;   // R4
    for (const std::unique_ptr<Enemy>& enemy : enemies_) {
        if (enemy->x() < left) left = enemy->x();
        const float enemyRight = enemy->x() + enemy->bounds().w;   // R4: use actual width.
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
        const float bottom = enemy->y() + enemy->bounds().h;   // R4: use actual height.
        if (bottom > lowest) lowest = bottom;
    }
    return lowest;
}
