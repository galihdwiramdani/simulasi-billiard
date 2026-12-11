#pragma once
#include <SFML/Graphics.hpp>

class Cushion {

private:
    sf::RectangleShape shape;
    sf::Vector2f       origin;
    float              width;
    float              height;

public:
    Cushion(sf::Vector2f o, float w, float h);

    void render(sf::RenderWindow& window);

    sf::Vector2f getOrigin() const;
    float        getWidth()  const;
    float        getHeight() const;
};
