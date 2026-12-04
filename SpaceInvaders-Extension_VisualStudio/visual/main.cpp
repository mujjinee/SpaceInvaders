// =====================================================================
// main.cpp -- window and game loop                     (PROVIDED, visual)
//
// WEEK 13 version. Every frame (60 times a second):
//     1. read window events (keys, close button)
//     2. game.update(action, dt)   <- your PA1-PA4 code runs here
//     3. draw everything           <- only READS your objects
//
// Keys: Left/Right or A/D move, Space shoots,
//       R = new round, H = lose a life (test), Esc = quit.
//       F5 = feature menu, N = next level in R1.
//       Tab switches between human and computer control in R6.
// You do not need to change this file for PA1-PA4.
// EXTENSION: add your drawing calls in step 3 (see README.md).
// =====================================================================
#include <SFML/Graphics.hpp>
#include "Game.hpp"
#include "Input.hpp"
#include "Draw.hpp"
#include "DrawWeek13.hpp"
#include "PixelFont.hpp"
#include "DrawExtension.hpp"   // the pictures for R1 ... R6
#include <cstdlib>   // std::srand
#include <ctime>     // std::time

namespace {
// Array index 0 means R1, index 1 means R2, and so on.
constexpr int FEATURE_COUNT = 6;
const char* const FEATURES[FEATURE_COUNT] = {
    "R1  LEVELS",
    "R2  DIVER",
    "R3  POWER-UP",
    "R4  BOSS",
    "R5  LEVEL FILE",
    "R6  AUTO PLAY",
};

void drawFeatureMenu(sf::RenderTarget& window, int cursor) {

    // Dim the game behind the menu, then draw the panel over it.
    drawBox(window, 0.0f, 0.0f, WIDTH, HEIGHT, sf::Color(0, 0, 0, 180));
    drawBox(window, 180.0f, 120.0f, 440.0f, 360.0f, COLOR_PANEL);
    drawBox(window, 180.0f, 120.0f, 440.0f, 2.0f, sf::Color::Yellow);
    drawText(window, "FEATURE OPTIONS", 224.0f, 154.0f, 3.0f, sf::Color::Yellow);

    // Start below the title and leave 32 pixels between labels.
    float y = 215.0f;
    for (int index = 0; index < FEATURE_COUNT; ++index) {
        // The arrow and yellow text show which row Enter will select.
        sf::Color color = COLOR_PALE;
        if (index == cursor) {
            color = sf::Color::Yellow;
            drawText(window, ">", 202.0f, y, 2.0f, color);
        }
        drawText(window, FEATURES[index], 224.0f, y, 2.0f, color);
        y += 32.0f;
    }

    drawText(window, "UP/DOWN: MOVE  ENTER: SELECT", 224.0f, 426.0f, 2.0f, COLOR_PALE);
    drawText(window, "F5 OR ESC: CLOSE", 224.0f, 450.0f, 2.0f, COLOR_PALE);
}
}  // namespace

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));   // different enemy shots each game
    sf::RenderWindow window(sf::VideoMode({800u, 600u}), "CP2 Space Invaders");
    window.setFramerateLimit(60);       // at most 60 frames per second
    window.setKeyRepeatEnabled(false);  // a held key sends ONE KeyPressed event

    Game game;
    Input input;
    // Start with the menu closed. F5 changes this flag.
    bool featureMenuOpen = false;
    // The cursor starts on R1. A value of -1 means no feature is selected yet.
    int featureCursor = 0;
    int selectedFeature = -1;
    sf::Clock clock;    // measures the time between two frames

    while (window.isOpen()) {
        // ---- 1. events --------------------------------------------------
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) window.close();
            input.handleEvent(*event);   // remembers held keys for the Action

            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::F5 && !game.enteringName()) {
                    featureMenuOpen = !featureMenuOpen;
                    continue;
                }
                if (featureMenuOpen) {
                    // Stop the cursor at the first and last rows.
                    if (key->code == sf::Keyboard::Key::Up && featureCursor > 0) {
                        --featureCursor;
                    }
                    if (key->code == sf::Keyboard::Key::Down && featureCursor < FEATURE_COUNT - 1) {
                        ++featureCursor;
                    }

                    // Enter confirms the feature and returns to the game.
                    if (key->code == sf::Keyboard::Key::Enter) {
                        selectedFeature = featureCursor;
                        // The array starts at 0 but the assignment starts at R1.
                        game.selectFeature(selectedFeature + 1);
                        featureMenuOpen = false;
                    }
                    if (key->code == sf::Keyboard::Key::Escape) {
                        featureMenuOpen = false;
                    }
                    continue;
                }
            }
            // While the menu is open, skip gameplay and name-entry shortcuts.
            if (featureMenuOpen) continue;

            if (game.enteringName()) {
                // While a name is typed, letters go to the name, not to R / H.
                if (const auto* text = event->getIf<sf::Event::TextEntered>()) {
                    if (text->unicode < 128) game.typeLetter(static_cast<char>(text->unicode));
                }
                if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                    if (key->code == sf::Keyboard::Key::Backspace) game.eraseLetter();
                    if (key->code == sf::Keyboard::Key::Enter) game.confirmName();
                    if (key->code == sf::Keyboard::Key::Escape) window.close();
                }
                continue;
            }
            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Escape) window.close();
                if (key->code == sf::Keyboard::Key::R) game.restart();
                if (key->code == sf::Keyboard::Key::H) game.testHit();
                if (key->code == sf::Keyboard::Key::N) game.nextLevel();      // R1: only works when levels are enabled
                if (key->code == sf::Keyboard::Key::Tab) game.toggleAgent();  // R6: switch AI on or off
            }
        }
        if (!window.isOpen()) break;

        // ---- 2. update -------------------------------------------------
        // dt = seconds since the last frame, capped at 0.05 s (e.g. after
        // the window was dragged).
        float dt = clock.restart().asSeconds();
        if (dt > 0.05f) dt = 0.05f;
        // Keep measuring frame time while paused so resuming uses a normal dt.
        if (!featureMenuOpen) game.update(input.currentAction(), dt);

        // ---- 3. draw ---------------------------------------------------
        const Session& session = game.session();
        drawBackground(window);
        drawFleet(window, session.fleet());                    // PA2 and R4
        // R2: the diver is no longer drawn by the fleet after it leaves.
        if (const Enemy* diver = game.divingEnemy()) drawDiver(window, diver->bounds());
        for (const PowerUp& item : game.powerUps()) drawPowerUp(window, item.area);
        // R3: put the timer near the top to leave room for the F5 hint.
        if (game.rapidTime() > 0.0f) {
            drawText(window, "RAPID", 24.0f, 49.0f, 2.0f, COLOR_GREEN);
            drawBox(window, 96.0f, 52.0f, 100.0f * game.rapidTime() / RAPID_FIRE_TIME,
                     8.0f, COLOR_GREEN);
        }
        drawExplosions(window, game.explosions());             // PA3
        drawShots(window, session.playerShots());              // PA1
        drawShots(window, session.enemyShots());               // PA1
        drawPlayer(window, session.player(), game.shipVisible());
        drawHud(window, session.score(), session.player().lives(), game.best(), "");
        if (game.levelsEnabled()) {
            // R1 has no fixed last level, so show only the current number.
            drawText(window, "LEVEL " + std::to_string(game.level()), 330.0f, 20.0f,
                     2.0f, COLOR_GOLD);
        }
        drawKeys(window, game.agentOn());  // R6: show who is controlling the ship.

        // Round over (PA4): a message, the top-5 table, maybe a name box.
        if (session.status() != Status::Playing) {
            bool won = (session.status() == Status::Won);
            drawMessage(window, won ? "YOU WIN" : "GAME OVER", won ? COLOR_GOLD : COLOR_RED,
                        game.enteringName() ? "" : "PRESS R TO PLAY AGAIN");
            if (game.enteringName()) {
                drawNameEntry(window, game.typedName(), game.newRank());
            } else {
                drawHighScores(window, game.highScores(), 300.0f, 370.0f);
            }
        }
        // Show the confirmed selection separately from the menu cursor.
        if (selectedFeature >= 0) {
            const std::string label = std::string("SELECTED: ") + FEATURES[selectedFeature];
            drawText(window, label, (WIDTH - textWidth(label, 2.0f)) / 2.0f,
                     48.0f, 2.0f, sf::Color::Yellow);
        }
        if (featureMenuOpen) drawFeatureMenu(window, featureCursor);
        // Place the hint halfway between its old left and centered positions.
        drawText(window, "F5: SELECT", 270.0f, 576.0f, 2.0f, sf::Color::Yellow);
        window.display();   // show the finished frame
    }
    return 0;
}
