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
//       N = next level, Tab = agent / human: both keys are connected, but
//       they do nothing until you fill in Game::nextLevel() and
//       Game::toggleAgent() in Game.cpp.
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

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));   // different enemy shots each game
    sf::RenderWindow window(sf::VideoMode({800u, 600u}), "CP2 Space Invaders");
    window.setFramerateLimit(60);       // at most 60 frames per second
    window.setKeyRepeatEnabled(false);  // a held key sends ONE KeyPressed event

    Game game;
    Input input;
    sf::Clock clock;    // measures the time between two frames

    while (window.isOpen()) {
        // ---- 1. events --------------------------------------------------
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) window.close();
            input.handleEvent(*event);   // remembers held keys for the Action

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
                if (key->code == sf::Keyboard::Key::N) game.nextLevel();      // R1 (empty for now)
                if (key->code == sf::Keyboard::Key::Tab) game.toggleAgent();  // R6 (empty for now)
            }
        }
        if (!window.isOpen()) break;

        // ---- 2. update -------------------------------------------------
        // dt = seconds since the last frame, capped at 0.05 s (e.g. after
        // the window was dragged).
        float dt = clock.restart().asSeconds();
        if (dt > 0.05f) dt = 0.05f;
        game.update(input.currentAction(), dt);

        // ---- 3. draw ---------------------------------------------------
        const Session& session = game.session();
        drawBackground(window);
        drawFleet(window, session.fleet());                    // PA2
        drawExplosions(window, game.explosions());             // PA3
        drawShots(window, session.playerShots());              // PA1
        drawShots(window, session.enemyShots());               // PA1
        drawPlayer(window, session.player(), game.shipVisible());
        drawHud(window, session.score(), session.player().lives(), game.best(), "");
        drawKeys(window, false);   // the keys, bottom right. R6: pass true while your agent plays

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
        window.display();   // show the finished frame
    }
    return 0;
}
