#pragma once
#include <SFML/Graphics.hpp>
#include "Cushion.hpp"

class PoolBall {

private:
    sf::CircleShape shadow;
    sf::CircleShape ball;
    sf::CircleShape shine;
    sf::VertexArray stripeMesh;
    sf::VertexArray markMesh;
    sf::Color       stripeColor;
    float           rot[9];
    bool            dirty;
    sf::Vector2f    origin;
    sf::Vector2f    speed;
    float           radius;
    bool            striped;
    int             number;
    bool            active;    

    void rebuildMarks();
    void roll(float dx, float dy);

public:
    PoolBall(float r, sf::Vector2f o, sf::Color color,
             bool striped = false, int number = 0);

    void render(sf::RenderWindow& window);

    void setOrigin(sf::Vector2f o);
    void setSpeed(sf::Vector2f s);
    void move(float dt);
    bool bounceOff(const Cushion& cushion);
    bool collideWith(PoolBall& other);

    sf::Vector2f getOrigin() const;
    sf::Vector2f getSpeed()  const;
    float        getRadius() const;
    bool         isStriped() const;
    bool         isMoving()  const;
    bool         isActive()  const;
    void         setActive(bool a);
    int          getNumber() const;
};
