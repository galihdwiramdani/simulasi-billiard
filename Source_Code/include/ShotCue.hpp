#pragma once
#include <SFML/Graphics.hpp>

class ShotCue {

private:
    sf::Vector2f       origin;
    float              angle;
    float              power;

public:
    ShotCue();

    void setOrigin(sf::Vector2f o);
    void setAngle(float a);
    void setPower(float p);

    float getAngle() const;
    float getPower() const;

    sf::Vector2f getDirection() const;

    void render(sf::RenderWindow& window);
};
