#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Ui.hpp"

enum MenuAction { MENU_NONE, MENU_START, MENU_QUIT };

class MenuScreen {

private:
    enum Page { PAGE_MAIN, PAGE_OPTIONS, PAGE_HELP };

    struct Star {
        float x, y, r, phase;
    };

    Page              page;
    std::vector<Star> stars;
    float             time;

    bool hideGuide;
    bool showHint;

    Ui::Button btnSolo;
    Ui::Button btnHelp;
    Ui::Button btnQuit;
    Ui::Button btnStart;
    Ui::Button btnBack;

    void renderBackground(sf::RenderWindow& window);
    void renderMain(sf::RenderWindow& window, sf::Vector2f mouse);
    void renderOptions(sf::RenderWindow& window, sf::Vector2f mouse);
    void renderHelp(sf::RenderWindow& window, sf::Vector2f mouse);

public:
    MenuScreen();

    void showMain();
    bool goBack();

    void update(float dt);
    MenuAction handleClick(sf::Vector2f p);
    void render(sf::RenderWindow& window, sf::Vector2f mouse);

    bool isGuideHidden() const;
    bool isHintShown()   const;
};
