// =====================================================================
// DrawExtension.cpp -- pictures for the feature requests (PROVIDED, visual)
//
// Like Draw.cpp, everything is made of drawBox and drawText.
// You do not need to change this file.
// =====================================================================
#include "DrawExtension.hpp"
#include "Draw.hpp"        // the colors
#include "PixelFont.hpp"   // drawBox, drawText, textWidth

namespace {   // helpers private to this file

// Each picture is a list of rows; '1' = colored pixel.
const int DIVER_ROWS = 8;
const int DIVER_COLS = 8;
const char* DIVER_PICTURE[DIVER_ROWS] = {
    "10000001",
    "11000011",
    "11111111",
    "11011011",
    "01111110",
    "00111100",
    "00011000",
    "00011000",
};

const int BOSS_ROWS = 7;
const int BOSS_COLS = 17;
const char* BOSS_PICTURE[BOSS_ROWS] = {
    "00011111111111000",
    "01111111111111110",
    "11100111111100111",
    "11111111111111111",
    "11111100000111111",
    "00111001110011100",
    "01100000000000110",
};

// Draw a picture (rows of '1'/'0') stretched over the rectangle area.
void drawPixels(sf::RenderTarget& window, const char* const rows[], int rowCount,
                int colCount, Rect area, sf::Color color) {
    float pixelW = area.w / colCount;
    float pixelH = area.h / rowCount;
    for (int r = 0; r < rowCount; r++) {
        for (int c = 0; c < colCount; c++) {
            if (rows[r][c] == '1') {
                drawBox(window, area.x + c * pixelW, area.y + r * pixelH,
                        pixelW + 0.2f, pixelH + 0.2f, color);
            }
        }
    }
}

}  // namespace

void drawKeys(sf::RenderTarget& window, bool agentOn) {
    const std::string keys = "ESC QUIT  N NEXT  TAB AI ";
    // The line ends 20 pixels from the right edge when it says "OFF".
    float x = WIDTH - 20.0f - textWidth(keys + "OFF", 2.0f);
    drawText(window, keys, x, 576.0f, 2.0f, COLOR_PALE);
    drawText(window, agentOn ? "ON" : "OFF", x + textWidth(keys, 2.0f), 576.0f, 2.0f,
             agentOn ? COLOR_GREEN : COLOR_PALE);
}

void drawLevel(sf::RenderTarget& window, int level, int levelCount) {
    std::string label = "LEVEL " + std::to_string(level) + " OF " + std::to_string(levelCount);
    drawText(window, label, 330.0f, 20.0f, 2.0f, COLOR_PALE);
}

void drawBanner(sf::RenderTarget& window, const std::string& text, sf::Color color) {
    drawText(window, text, (WIDTH - textWidth(text, 5.0f)) / 2.0f, 300.0f, 5.0f, color);
}

void drawDiver(sf::RenderTarget& window, Rect area) {
    drawPixels(window, DIVER_PICTURE, DIVER_ROWS, DIVER_COLS, area, COLOR_GREEN);
}

void drawPowerUp(sf::RenderTarget& window, Rect area) {
    float edge = area.w / 6.0f;
    drawBox(window, area.x, area.y, area.w, area.h, COLOR_GREEN);                       // frame
    drawBox(window, area.x + edge, area.y + edge, area.w - 2.0f * edge,
            area.h - 2.0f * edge, COLOR_BACKGROUND);
    drawBox(window, area.x + 2.0f * edge, area.y + 2.0f * edge, area.w - 4.0f * edge,
            area.h - 4.0f * edge, COLOR_GREEN);                                          // core
}

void drawRapidFire(sf::RenderTarget& window, float timeLeft, float fullTime) {
    if (timeLeft <= 0.0f || fullTime <= 0.0f) return;
    float part = timeLeft / fullTime;
    if (part > 1.0f) part = 1.0f;
    drawText(window, "RAPID", 200.0f, 576.0f, 2.0f, COLOR_GREEN);
    drawBox(window, 272.0f, 578.0f, 100.0f * part, 10.0f, COLOR_GREEN);
}

void drawBoss(sf::RenderTarget& window, Rect area, int hp, int maxHp, bool angry) {
    drawPixels(window, BOSS_PICTURE, BOSS_ROWS, BOSS_COLS, area, angry ? COLOR_RED : COLOR_GOLD);

    // HP bar above the boss: a dark background, then the part that is left.
    float part = (maxHp > 0) ? static_cast<float>(hp) / maxHp : 0.0f;
    if (part < 0.0f) part = 0.0f;
    if (part > 1.0f) part = 1.0f;
    float barY = area.y - 14.0f;
    drawBox(window, area.x, barY, area.w, 6.0f, COLOR_LINE);
    drawBox(window, area.x, barY, area.w * part, 6.0f, angry ? COLOR_RED : COLOR_GREEN);

    // The number sits right of the bar, or left of it near the right wall.
    std::string label = "HP " + std::to_string(hp);
    float textX = area.x + area.w + 8.0f;
    if (textX + textWidth(label, 2.0f) > WIDTH - 8.0f) textX = area.x - 8.0f - textWidth(label, 2.0f);
    drawText(window, label, textX, barY - 4.0f, 2.0f, COLOR_PALE);
}
