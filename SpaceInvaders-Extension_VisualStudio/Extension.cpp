// =====================================================================
// Extension.cpp -- YOUR feature requests go here            (YOUR FILE)
//
// The code of everything you declared in Extension.hpp.
// Plain C++, no SFML: like your PAs.
// =====================================================================
#include "Extension.hpp"


#include <cmath>
#include <fstream>

Rect BossEnemy::bounds() const {
    return {x(), y(), 136.0f, 56.0f};
}

void BossEnemy::hit() {
    if (hp_ == 0) return;

    --hp_;
    // Enemy::hit marks the enemy dead. Wait until the boss runs out of HP.
    if (hp_ == 0) Enemy::hit();
}

bool readLevelSettings(const std::string& path, int level, LevelSettings& settings) {
    std::ifstream file(path);
    if (!file || level < 1) return false;

    // Entries are listed from level 1 onward. Each starts with speed and row count.
    // Match the original formation's maximum dimensions to keep enemies on screen.
    for (int number = 1; number <= level; ++number) {
        LevelSettings entry;
        int rowCount = 0;
        if (!(file >> entry.speed >> rowCount)) return false;
        if (!std::isfinite(entry.speed) || entry.speed <= 0.0f || entry.speed > 400.0f) return false;
        if (rowCount < 1 || rowCount > FORMATION_ROWS) return false;

        bool hasEnemy = false;
        for (int row = 0; row < rowCount; ++row) {
            std::string layout;
            if (!(file >> layout) || layout.size() > FORMATION[0].size()) return false;
            for (char cell : layout) {
                if (cell == 'N' || cell == 'R' || cell == 'A') {
                    hasEnemy = true;
                } else if (cell != '.') {
                    return false;
                }
            }
            entry.rows.push_back(layout);
        }
        if (!hasEnemy) return false;

        // Only publish a complete valid entry so callers can safely use defaults.
        if (number == level) {
            settings = entry;
            return true;
        }
    }
    return false;
}

Action chooseAgentAction(const Session& session) {
    Action action;
    const Enemy* target = nullptr;
    const float shipCenter = session.player().x() + PLAYER_W / 2.0f;

    // Aim at an enemy in the lowest row. Within that row, prefer a nearby enemy.
    for (const auto& enemy : session.fleet().enemies()) {
        if (!enemy->alive()) continue;
        const float center = enemy->x() + ENEMY_W / 2.0f;
        if (target == nullptr || enemy->y() > target->y() ||
            (enemy->y() == target->y() &&
             std::abs(center - shipCenter) < std::abs(target->x() + ENEMY_W / 2.0f - shipCenter))) {
            target = enemy.get();
        }
    }
    if (target == nullptr) return action;

    const float difference = target->x() + ENEMY_W / 2.0f - shipCenter;
    // Leave a small gap where the ship can stop instead of jittering left and right.
    if (difference < -12.0f) action.move = -1;
    if (difference > 12.0f) action.move = 1;
    action.shoot = true;
    return action;
}
