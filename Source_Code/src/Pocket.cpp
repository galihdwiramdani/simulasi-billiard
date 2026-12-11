#include "Pocket.hpp"
using namespace sf;

Pocket::Pocket(Vector2f o, float r) {
    origin = o;
    radius = r;

    plate.setRadius(r + 6.0f);
    plate.setOrigin(r + 6.0f, r + 6.0f);
    plate.setPosition(o);
    plate.setFillColor(Color(112, 115, 128));
    plate.setOutlineThickness(2.0f);
    plate.setOutlineColor(Color(38, 38, 48));

    shape.setRadius(r);
    shape.setOrigin(r, r);
    shape.setPosition(o);
    shape.setFillColor(Color(4, 4, 8));
    shape.setOutlineThickness(2.0f);
    shape.setOutlineColor(Color(30, 30, 40));

    depth.setRadius(r * 0.62f);
    depth.setOrigin(r * 0.62f, r * 0.62f);
    depth.setPosition(o);
    depth.setFillColor(Color(0, 0, 0));
}

void Pocket::render(RenderWindow& window) {
    window.draw(plate);
    window.draw(shape);
    window.draw(depth);
}

Vector2f Pocket::getOrigin() const { return origin; }
float    Pocket::getRadius() const { return radius; }

bool Pocket::captures(Vector2f p) const {
    float dx = p.x - origin.x;
    float dy = p.y - origin.y;
    return dx * dx + dy * dy < radius * radius;
}
