#pragma once
#include <SFML/Graphics.hpp>

class Pocket {

private:
    sf::CircleShape plate;
    sf::CircleShape shape;
    sf::CircleShape depth;
    sf::Vector2f    origin;
    float           radius;

public:
    Pocket(sf::Vector2f o, float r);

    void render(sf::RenderWindow& window);

    bool captures(sf::Vector2f p) const;

    sf::Vector2f getOrigin() const;
    float        getRadius() const;
};
