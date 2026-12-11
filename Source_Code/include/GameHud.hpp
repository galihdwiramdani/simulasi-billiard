#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Ui.hpp"
#include "PoolBall.hpp"
#include "GameRules.hpp"

enum HudAction { HUD_NONE, HUD_MENU, HUD_RESET, HUD_FULLSCREEN, HUD_HANDLED };

class GameHud {
private:
    Ui::Button btnMenu;
    Ui::Button btnReset;
    Ui::Button btnFullscreen;
    bool guideOn;
    bool hintOn;
    int shots;
    float elapsed;
public:
    GameHud();
    void configure(bool guideVisible, bool hintVisible);
    void resetStats();
    void addShot();
    void update(float dt);
    HudAction handleClick(sf::Vector2f p);
    bool isGuideOn() const;
    void render(sf::RenderWindow& window, sf::Vector2f mouse,
                bool idle, bool charging,
                const GameRules& rules, const std::vector<PoolBall>& balls);
    void renderGameOver(sf::RenderWindow& window, int winner);
};
