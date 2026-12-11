#include "MouseController.hpp"
#include "Constants.hpp"
#include "Theme.hpp"
#include "Ui.hpp"
#include <cmath>
using namespace sf;

MouseController::MouseController() {
    holding      = false;
    wasPressed   = false;
    dragStart    = Vector2f(0.0f, 0.0f);
    lockedAngle  = 0.0f;
    currentPower = 0.0f;
    shotPower    = 0.0f;
}

bool MouseController::update(const RenderWindow& window, ShotCue& cue,
                             const PoolBall& cueBall, bool idle) {
    bool pressed = window.hasFocus() && Mouse::isButtonPressed(Mouse::Left);

    if (!idle) {
        reset();
        wasPressed = pressed;
        return false;
    }

    Vector2i mouse = Mouse::getPosition(window);
    Vector2f mousePos = window.mapPixelToCoords(mouse);
    Vector2f ball = cueBall.getOrigin();

    cue.setOrigin(ball);

    bool fired = false;

    if (pressed && !wasPressed) {
        holding      = true;
        dragStart    = mousePos;
        lockedAngle  = std::atan2(mousePos.y - ball.y, mousePos.x - ball.x);
        currentPower = 0.0f;
    }

    if (holding) {
        cue.setAngle(lockedAngle);

        Vector2f aimDir(std::cos(lockedAngle), std::sin(lockedAngle));

        Vector2f dragVec = mousePos - dragStart;

        float pullDistance = -(dragVec.x * aimDir.x + dragVec.y * aimDir.y);

        float ratio = pullDistance / MAX_DRAG_DISTANCE;
        if (ratio < 0.0f) ratio = 0.0f;
        if (ratio > 1.0f) ratio = 1.0f;

        currentPower = ratio;
        cue.setPower(currentPower);

        if (!pressed) {
            if (currentPower >= MIN_SHOT_POWER) {
                shotPower = currentPower;
                fired     = true;
            } else {
                shotPower = 0.0f;
            }
            holding      = false;
            currentPower = 0.0f;
            cue.setPower(0.0f);
        }
    } else {
        float aimAngle = std::atan2(mousePos.y - ball.y, mousePos.x - ball.x);
        cue.setAngle(aimAngle);
        cue.setPower(0.0f);
        currentPower = 0.0f;
    }

    wasPressed = pressed;
    return fired;
}

void MouseController::render(RenderWindow& window) {
    const float TENGAH = LEFT_PANEL_X + PANEL_W / 2.0f;
    const float BAR_X  = LEFT_PANEL_X + 62.0f;
    const float BAR_W  = 14.0f;
    const float BAR_Y  = 124.0f;
    const float BAR_H  = 260.0f;

    Ui::drawText(window, "TENAGA", TENGAH, 98.0f, 12, Theme::TEXT_MUTED, Ui::ALIGN_CENTER);

    Ui::drawRounded(window, BAR_X - 2.0f, BAR_Y - 2.0f, BAR_W + 4.0f, BAR_H + 4.0f,
                    6.0f, Color(12, 13, 24), 1.0f, Color(70, 74, 108));

    if (currentPower > 0.0f) {
        float fillH = BAR_H * currentPower;

        Color atas(255, 70, 60);
        Color bawah(80, 220, 110);
        if (currentPower < 0.5f) atas = Color(255, 215, 60);

        Ui::drawGradient(window, BAR_X, BAR_Y + BAR_H - fillH, BAR_W, fillH, atas, bawah);
    }

    for (int i = 0; i <= 4; i++) {
        float tickY = BAR_Y + BAR_H * i / 4.0f;
        float panjang = (i == 0 || i == 4) ? 8.0f : 5.0f;
        Ui::drawLine(window, Vector2f(BAR_X - 3.0f - panjang, tickY),
                     Vector2f(BAR_X - 3.0f, tickY), 1.5f, Color(150, 154, 185, 200));
    }

    Vector2f ujung(LEFT_PANEL_X + 28.0f, 132.0f + currentPower * 56.0f);
    Ui::drawCue(window, ujung, Vector2f(0.0f, 1.0f), 215.0f, 3.5f, 9.0f, true);
    Ui::drawCue(window, ujung, Vector2f(0.0f, 1.0f), 215.0f, 3.5f, 9.0f, false);

    int persen = (int)(currentPower * 100.0f + 0.5f);
    Ui::drawText(window, Ui::toText(persen) + "%", TENGAH, 424.0f, 18,
                 currentPower > 0.0f ? Theme::ACCENT_GOLD : Theme::TEXT_MUTED, Ui::ALIGN_CENTER);
}

void MouseController::consumeClick() {
    wasPressed = true;
    holding    = false;
}

void MouseController::reset() {
    holding      = false;
    currentPower = 0.0f;
    shotPower    = 0.0f;
}

float MouseController::getShotPower()    const { return shotPower; }
float MouseController::getCurrentPower() const { return currentPower; }
bool  MouseController::isCharging()      const { return holding; }
