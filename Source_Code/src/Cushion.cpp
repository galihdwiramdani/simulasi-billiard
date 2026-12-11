#include "Cushion.hpp"
using namespace sf;

Cushion::Cushion(Vector2f o, float w, float h) {
    origin = o;
    width  = w;
    height = h;

    shape.setSize(Vector2f(w, h));
    shape.setPosition(o);
    shape.setFillColor(Color(16, 104, 168));
}

void Cushion::render(RenderWindow& window) {
    window.draw(shape);
}

Vector2f Cushion::getOrigin() const { return origin; }
float    Cushion::getWidth()  const { return width; }
float    Cushion::getHeight() const { return height; }
