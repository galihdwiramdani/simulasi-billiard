#pragma once
#include <SFML/Graphics.hpp>

class AimGuide {
private:
    sf::VertexArray guideline;
    sf::VertexArray expectedPath;
    sf::CircleShape collisionDot;
    sf::CircleShape ghost;
    bool hasTarget;
public:
    AimGuide();
    void set(sf::Vector2f start, sf::Vector2f collision,
             sf::Vector2f expectedEnd, bool targetHit, float radius);
    void render(sf::RenderWindow& window);
};
