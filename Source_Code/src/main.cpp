#include <SFML/Graphics.hpp>
#include <vector>
#include <cmath>

#include "Constants.hpp"
#include "Theme.hpp"
#include "Ui.hpp"
#include "PoolBall.hpp"
#include "ShotCue.hpp"
#include "TableArena.hpp"
#include "Rack.hpp"
#include "SimulationController.hpp"
#include "MouseController.hpp"
#include "AimGuide.hpp"
#include "MenuScreen.hpp"
#include "GameRules.hpp"
#include "GameHud.hpp"
using namespace sf;

enum Screen { SCREEN_MENU, SCREEN_PLAY };

static bool fullscreen = false;

static void applyLogicalView(RenderWindow& window) {
    if (window.getSize().x == 0 || window.getSize().y == 0) return;
    float windowRatio = (float)window.getSize().x / (float)window.getSize().y;
    float viewRatio = WINDOW_WIDTH / WINDOW_HEIGHT;
    FloatRect viewport(0.0f, 0.0f, 1.0f, 1.0f);
    if (windowRatio > viewRatio) {
        viewport.width = viewRatio / windowRatio;
        viewport.left = (1.0f - viewport.width) / 2.0f;
    } else {
        viewport.height = windowRatio / viewRatio;
        viewport.top = (1.0f - viewport.height) / 2.0f;
    }
    View view(FloatRect(0.0f, 0.0f, WINDOW_WIDTH, WINDOW_HEIGHT));
    view.setViewport(viewport);
    window.setView(view);
}

static void toggleFullscreen(RenderWindow& window) {
    fullscreen = !fullscreen;
    if (fullscreen) window.create(VideoMode::getDesktopMode(), "Simulasi Billiard", Style::Fullscreen);
    else window.create(VideoMode((unsigned int)WINDOW_WIDTH, (unsigned int)WINDOW_HEIGHT),
                       "Simulasi Billiard", Style::Titlebar | Style::Close);
    window.setFramerateLimit(60);
    applyLogicalView(window);
}

static void newGame(std::vector<PoolBall>& balls, ShotCue& cue, MouseController& mouse,
                    GameHud& hud, GameRules& rules, bool& shotActive) {
    buildRack(balls);
    cue.setPower(0.0f);
    mouse.reset();
    hud.resetStats();
    rules.reset();
    shotActive = false;
}

int main() {

    RenderWindow window(
        VideoMode((unsigned int)WINDOW_WIDTH, (unsigned int)WINDOW_HEIGHT),
        "Simulasi Billiard"
    );
    window.setFramerateLimit(60);
    applyLogicalView(window);

    Ui::loadFont();

    TableArena arena;

    std::vector<PoolBall> balls;
    buildRack(balls);

    ShotCue cue;
    cue.setOrigin(balls[0].getOrigin());
    cue.setAngle(0.0f);

    SimulationController simulation(balls, arena);
    MouseController      mouse;
    AimGuide             guide;
    MenuScreen           menu;
    GameHud              hud;
    GameRules            rules;
    bool                 shotActive = false;

    Screen screen = SCREEN_MENU;

    Clock clock;

    while (window.isOpen()) {

        Vector2i mp = Mouse::getPosition(window);
        Vector2f mousePos = window.mapPixelToCoords(mp);

        Event event;

        while (window.pollEvent(event)) {

            if (event.type == Event::Closed) {
                window.close();
            }
            if (event.type == Event::Resized) applyLogicalView(window);
            if (event.type == Event::KeyPressed && event.key.code == Keyboard::F11) {
                toggleFullscreen(window);
                continue;
            }

            if (screen == SCREEN_MENU) {

                if (event.type == Event::KeyPressed && event.key.code == Keyboard::Escape) {
                    menu.goBack();
                }

                if (event.type == Event::MouseButtonPressed &&
                    event.mouseButton.button == Mouse::Left) {

                    Vector2f klik = window.mapPixelToCoords(Vector2i(event.mouseButton.x, event.mouseButton.y));
                    MenuAction aksi = menu.handleClick(klik);

                    if (aksi == MENU_QUIT) {
                        window.close();
                    }
                    else if (aksi == MENU_START) {
                        newGame(balls, cue, mouse, hud, rules, shotActive);
                        mouse.consumeClick();
                        hud.configure(!menu.isGuideHidden(), menu.isHintShown());
                        screen = SCREEN_PLAY;
                    }
                }
            }
            else {

                if (event.type == Event::KeyPressed) {
                    if (event.key.code == Keyboard::Escape) {
                        menu.showMain();
                        screen = SCREEN_MENU;
                    }
                    if (event.key.code == Keyboard::R) {
                        newGame(balls, cue, mouse, hud, rules, shotActive);
                    }
                }

                if (event.type == Event::MouseButtonPressed &&
                    event.mouseButton.button == Mouse::Left) {

                    Vector2f klik = window.mapPixelToCoords(Vector2i(event.mouseButton.x, event.mouseButton.y));
                    HudAction aksi = hud.handleClick(klik);

                    if (aksi != HUD_NONE) {
                        mouse.reset();
                        mouse.consumeClick();
                        cue.setPower(0.0f);
                    }
                    if (aksi == HUD_FULLSCREEN) {
                        toggleFullscreen(window);
                    }
                    if (aksi == HUD_MENU) {
                        menu.showMain();
                        screen = SCREEN_MENU;
                    }
                    if (aksi == HUD_RESET) {
                        newGame(balls, cue, mouse, hud, rules, shotActive);
                    }
                }
            }
        }

        float dt = clock.restart().asSeconds();
        if (dt > MAX_DT) dt = MAX_DT;

        if (screen == SCREEN_MENU) {

            menu.update(dt);
            menu.render(window, mousePos);
            window.display();
            continue;
        }

        bool bolehMembidik = simulation.isIdle() && !rules.isOver();

        bool fired = mouse.update(window, cue, balls[0], bolehMembidik);
        if (fired) {
            simulation.shoot(mouse.getShotPower(), cue.getAngle());
            cue.setPower(0.0f);
            hud.addShot();
            rules.clearMessage();
            shotActive = true;
        }

        simulation.update(dt);
        if (!rules.isOver()) hud.update(dt);

        bool idle = simulation.isIdle();

        
        if (shotActive && idle) {
            shotActive = false;
            rules.evaluateShot(simulation.getReport(), balls);
        }

        bool bisaMembidik = idle && !rules.isOver();

        if (bisaMembidik) {
            Vector2f titikTabrak, lintasanAkhir;
            bool kenaBola = false;
            simulation.traceAim(balls[0].getOrigin(), cue.getAngle(),
                                titikTabrak, lintasanAkhir, kenaBola);
            guide.set(balls[0].getOrigin(), titikTabrak, lintasanAkhir,
                      kenaBola, BALL_RADIUS);
        }

        window.clear(Theme::BG_TOP);

        hud.render(window, mousePos, idle, mouse.isCharging(), rules, balls);

        arena.render(window);

        for (size_t i = 0; i < balls.size(); i++) {
            balls[i].render(window);
        }

        
        if (bisaMembidik && hud.isGuideOn()) {
            guide.render(window);
        }

        if (bisaMembidik) {
            cue.render(window);
        }

        mouse.render(window);

        if (rules.isOver()) {
            hud.renderGameOver(window, rules.getWinner());
        }

        window.display();
    }

    return 0;
}
