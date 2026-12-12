#pragma once
#include <SFML/Graphics.hpp>
#include "PoolBall.hpp"
#include "ShotCue.hpp"

class MouseController {

private:
    bool         holding;
    bool         wasPressed;
    sf::Vector2f dragStart;
    float        lockedAngle;
    float        currentPower;
    float        shotPower;

public:
    MouseController();

    bool update(const sf::RenderWindow& window, ShotCue& cue,
                const PoolBall& cueBall, bool idle);

    void render(sf::RenderWindow& window);

    void  reset();
    void  consumeClick();
    float getShotPower()    const;
    float getCurrentPower() const;
    bool  isCharging()      const;
};