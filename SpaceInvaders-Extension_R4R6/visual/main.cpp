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
// 원본 과제 안내. 현재 버전에서는 N과 Tab 키가 구현되어 있다.
//       N = next level, Tab = agent / human: both keys are connected, but
//       they do nothing until you fill in Game::nextLevel() and
//       Game::toggleAgent() in Game.cpp.
/* R4
 * N으로 다음 레벨에 이동한다.
 */
//       N = next level.
/* R6
 * Tab으로 같은 라운드에서 사람 조작과 자동 조작을 전환한다.
 */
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
                /* 원본 안내: R1 (empty for now). 현재는 R4 레벨 전환에 연결되어 있다. */
                /* R4
                 * N 이벤트를 받으면 Game에 다음 레벨을 요청한다. 이동 가능 여부는 Game에서 판단한다.
                 */
                /* N 키를 한 번 누르면 현재 세션에 다음 레벨 진행을 요청한다. */
                if (key->code == sf::Keyboard::Key::N) game.nextLevel();      // R4
                /* 원본 안내: R6 (empty for now). 현재는 R6 자동 조작 전환에 연결되어 있다. */
                /* R6
                 * Tab 이벤트를 받으면 조작 상태를 전환한다. 이 위치는 이름 입력 분기 뒤에 있어 이름 입력 중에는 실행되지 않는다.
                 */
                /* Tab을 한 번 누르면 같은 세션에서 키보드와 자동 조작을 서로 전환한다. */
                if (key->code == sf::Keyboard::Key::Tab) game.toggleAgent();  // R6: switch AI on or off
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
        /* R4
         * 보스를 편대에 넣으므로 별도 그리기 루프 없이 기존 drawFleet()에서 보스도 표시한다.
         */
        /* 세션의 편대를 그린다. 보스 레벨에서는 이 편대에 들어 있는 보스도 같은 함수가 그린다. */
        drawFleet(window, session.fleet());                    // PA2
        drawExplosions(window, game.explosions());             // PA3
        drawShots(window, session.playerShots());              // PA1
        drawShots(window, session.enemyShots());               // PA1
        drawPlayer(window, session.player(), game.shipVisible());
        drawHud(window, session.score(), session.player().lives(), game.best(), "");
        /* R4
         * HUD에 현재 레벨을 표시한다. 레벨 상한이 없어 현재 번호만 보여 준다.
         */
        /* 현재 레벨 번호를 문자열로 바꿔 HUD 상단에 표시한다. */
        drawText(window, "LEVEL " + std::to_string(game.level()), 330.0f, 20.0f, 2.0f, COLOR_GOLD);
        /* R6
         * 실제 조작 상태를 HUD에 전달해 AI ON/OFF 표시와 게임 입력을 일치시킨다.
         */
        /* 현재 자동 조작 상태를 전달해 HUD에 AI ON 또는 AI OFF를 표시한다. */
        drawKeys(window, game.agentOn());   // the keys, bottom right. R6: pass true while your agent plays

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
