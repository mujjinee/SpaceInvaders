// =====================================================================
// DrawWeek13.cpp -- drawing for PA3 and PA4 objects     (PROVIDED, visual)
//
// You do not need to change this file for PA1-PA4.
// =====================================================================
#include "DrawWeek13.hpp"
#include "Draw.hpp"
#include "PixelFont.hpp"

void drawExplosions(sf::RenderTarget& window, const std::vector<Explosion>& explosions) {
    // 8 directions around the center: right, down-right, down, ...
    const float DX[8] = {1.0f, 0.7f, 0.0f, -0.7f, -1.0f, -0.7f, 0.0f, 0.7f};
    const float DY[8] = {0.0f, 0.7f, 1.0f, 0.7f, 0.0f, -0.7f, -1.0f, -0.7f};
    for (const Explosion& explosion : explosions) {
        if (!explosion.alive()) continue;
        // progress goes from 0 (just exploded) to 1 (finished)
        float progress = 1.0f - explosion.timeLeft() / EXPLOSION_TIME;
        float centerX = explosion.x() + ENEMY_W / 2.0f;
        float centerY = explosion.y() + ENEMY_H / 2.0f;
        float radius = 4.0f + progress * 22.0f;    // the burst spreads out
        float size = 5.0f - progress * 3.0f;       // and the pieces shrink
        for (int i = 0; i < 8; i++) {
            drawBox(window, centerX + DX[i] * radius - size / 2.0f,
                    centerY + DY[i] * radius - size / 2.0f, size, size, COLOR_GOLD);
        }
    }
}

void drawHighScores(sf::RenderTarget& window, const HighScores& table, float x, float y) {
    drawText(window, "TOP 5", x, y, 2.0f, COLOR_CYAN);
    if (table.count() == 0) {
        drawText(window, "NO SCORES YET", x, y + 22.0f, 2.0f, COLOR_PALE);
        return;
    }
    for (int i = 0; i < table.count(); i++) {
        const ScoreEntry& entry = table.entries()[i];
        float rowY = y + 22.0f + i * 18.0f;
        drawText(window, std::to_string(i + 1) + ". " + entry.name, x, rowY, 2.0f, COLOR_PALE);
        drawText(window, std::to_string(entry.score), x + 110.0f, rowY, 2.0f, COLOR_GOLD);
    }
}

void drawNameEntry(sf::RenderTarget& window, const std::string& name, int rank) {
    drawBox(window, 115.0f, 360.0f, 570.0f, 110.0f, COLOR_PANEL);
    drawBox(window, 115.0f, 360.0f, 570.0f, 2.0f, COLOR_GOLD);
    drawBox(window, 115.0f, 468.0f, 570.0f, 2.0f, COLOR_GOLD);
    std::string title = "NEW HIGH SCORE #" + std::to_string(rank);
    drawText(window, title, (WIDTH - textWidth(title, 3.0f)) / 2.0f, 375.0f, 3.0f, COLOR_GOLD);
    std::string line = "YOUR NAME: " + name + "_";
    drawText(window, line, (WIDTH - textWidth(line, 2.5f)) / 2.0f, 410.0f, 2.5f, COLOR_PALE);
    std::string help = "TYPE 3 LETTERS - ENTER TO SAVE";
    drawText(window, help, (WIDTH - textWidth(help, 2.0f)) / 2.0f, 442.0f, 2.0f, COLOR_LINE);
}
