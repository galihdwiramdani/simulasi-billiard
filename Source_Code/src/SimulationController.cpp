#include "SimulationController.hpp"
#include "Constants.hpp"
#include <cmath>
#include <algorithm>
using namespace sf;

SimulationController::SimulationController(std::vector<PoolBall>& b, TableArena& a)
    : balls(b), arena(a) {
}

void SimulationController::shoot(float power, float angle) {
    if (balls.empty() || !isIdle()) return;

    if (power < 0.0f) power = 0.0f;
    if (power > 1.0f) power = 1.0f;

    report = ShotReport();

    Vector2f arah(std::cos(angle), std::sin(angle));
    balls[0].setSpeed(arah * (power * MAX_SHOT_SPEED));
}

void SimulationController::step(float dt) {
    const std::vector<Cushion>& cushions = arena.getCushions();

    for (size_t i = 0; i < balls.size(); i++) {
        balls[i].move(dt);
    }

    for (size_t i = 0; i < balls.size(); i++) {
        for (size_t j = i + 1; j < balls.size(); j++) {
            bool kena = balls[i].collideWith(balls[j]);
            if (kena && i == 0 && report.firstHit < 0) {
                report.firstHit = balls[j].getNumber();
            }
        }
    }

    for (size_t i = 0; i < balls.size(); i++) {
        for (size_t j = 0; j < cushions.size(); j++) {
            balls[i].bounceOff(cushions[j]);
        }
    }

    checkPockets();
}

void SimulationController::checkPockets() {
    const std::vector<Pocket>& pockets = arena.getPockets();

    for (size_t i = 0; i < balls.size(); i++) {
        if (!balls[i].isActive()) continue;

        for (size_t p = 0; p < pockets.size(); p++) {
            if (pockets[p].captures(balls[i].getOrigin())) {
                balls[i].setActive(false);
                if (i == 0) report.cuePocketed = true;
                else        report.pocketed.push_back(balls[i].getNumber());
                break;
            }
        }
    }
}

void SimulationController::update(float dt) {
    int   langkah = (int)(dt / SUB_DT) + 1;
    float h       = dt / langkah;

    for (int s = 0; s < langkah; s++) {
        step(h);
    }
}

const ShotReport& SimulationController::getReport() const {
    return report;
}

bool SimulationController::isIdle() const {
    for (size_t i = 0; i < balls.size(); i++) {
        if (balls[i].isMoving()) return false;
    }
    return true;
}

void SimulationController::traceAim(Vector2f start, float angle, Vector2f& collision,
                                    Vector2f& expectedEnd, bool& targetHit) const {
    Vector2f dir(std::cos(angle), std::sin(angle));
    float nearest = 100000.0f;
    int targetIndex = -1;

   
    for (size_t i = 1; i < balls.size(); ++i) {
        if (!balls[i].isActive()) continue;
        float combinedRadius = balls[0].getRadius() + balls[i].getRadius();
        Vector2f f = start - balls[i].getOrigin();
        float b = f.x * dir.x + f.y * dir.y;
        float c = f.x*f.x + f.y*f.y - combinedRadius*combinedRadius;
        float discriminant = b*b - c;
        if (discriminant < 0.0f) continue;
        float t = -b - std::sqrt(discriminant);
        if (t >= 0.0f && t < nearest) { nearest = t; targetIndex = (int)i; }
    }

    
    if (targetIndex < 0) {
        float left = TABLE_X + BALL_RADIUS;
        float right = TABLE_X + TABLE_WIDTH - BALL_RADIUS;
        float top = TABLE_Y + BALL_RADIUS;
        float bottom = TABLE_Y + TABLE_HEIGHT - BALL_RADIUS;
        if (dir.x > 0.0001f) nearest = std::min(nearest, (right - start.x) / dir.x);
        if (dir.x < -0.0001f) nearest = std::min(nearest, (left - start.x) / dir.x);
        if (dir.y > 0.0001f) nearest = std::min(nearest, (bottom - start.y) / dir.y);
        if (dir.y < -0.0001f) nearest = std::min(nearest, (top - start.y) / dir.y);
        if (nearest < 0.0f || nearest > 100000.0f) nearest = 0.0f;
        collision = start + dir * nearest;
        expectedEnd = collision;
        targetHit = false;
        return;
    }

    targetHit = true;
    Vector2f targetCenter = balls[targetIndex].getOrigin();
    Vector2f cueAtContact = start + dir * nearest;
    Vector2f normal = targetCenter - cueAtContact;
    float normalLength = std::sqrt(normal.x*normal.x + normal.y*normal.y);
    if (normalLength > 0.0001f) normal /= normalLength;
    else normal = dir;

    collision = targetCenter - normal * balls[targetIndex].getRadius();

  
    float pathDistance = 100000.0f;
    float left = TABLE_X + BALL_RADIUS;
    float right = TABLE_X + TABLE_WIDTH - BALL_RADIUS;
    float top = TABLE_Y + BALL_RADIUS;
    float bottom = TABLE_Y + TABLE_HEIGHT - BALL_RADIUS;
    if (normal.x > 0.0001f) pathDistance = std::min(pathDistance, (right - targetCenter.x) / normal.x);
    if (normal.x < -0.0001f) pathDistance = std::min(pathDistance, (left - targetCenter.x) / normal.x);
    if (normal.y > 0.0001f) pathDistance = std::min(pathDistance, (bottom - targetCenter.y) / normal.y);
    if (normal.y < -0.0001f) pathDistance = std::min(pathDistance, (top - targetCenter.y) / normal.y);
    if (pathDistance < 0.0f || pathDistance > 100000.0f) pathDistance = 0.0f;
    expectedEnd = targetCenter + normal * pathDistance;
}
