#include "ShotCue.hpp"
#include "Constants.hpp"
#include "Ui.hpp"
#include <cmath>
using namespace sf;

ShotCue::ShotCue() {
    origin = Vector2f(0.0f, 0.0f);
    angle  = 0.0f;
    power  = 0.0f;
}

void ShotCue::setOrigin(Vector2f o) { origin = o; }
void ShotCue::setAngle(float a)     { angle = a; }

void ShotCue::setPower(float p) {
    if (p < 0.0f) p = 0.0f;
    if (p > 1.0f) p = 1.0f;
    power = p;
}

float ShotCue::getAngle() const { return angle; }
float ShotCue::getPower() const { return power; }

Vector2f ShotCue::getDirection() const {
    return Vector2f(std::cos(angle), std::sin(angle));
}

void ShotCue::render(RenderWindow& window) {
    float jarak  = BALL_RADIUS + CUE_GAP + power * MAX_PULL;
    Vector2f arah = getDirection();
    Vector2f ujung = origin - arah * jarak;
    Vector2f belakang = arah * -1.0f;

    Ui::drawCue(window, ujung, belakang, CUE_LENGTH, CUE_WIDTH * 0.5f, CUE_WIDTH * 1.2f, true);
    Ui::drawCue(window, ujung, belakang, CUE_LENGTH, CUE_WIDTH * 0.5f, CUE_WIDTH * 1.2f, false);
}
