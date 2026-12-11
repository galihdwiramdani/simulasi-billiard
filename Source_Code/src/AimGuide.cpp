#include "AimGuide.hpp"
using namespace sf;

AimGuide::AimGuide() : guideline(Lines), expectedPath(Lines), hasTarget(false) {
    collisionDot.setRadius(4.0f);
    collisionDot.setOrigin(4.0f, 4.0f);
    collisionDot.setFillColor(Color(255, 70, 170));
    collisionDot.setOutlineThickness(1.0f);
    collisionDot.setOutlineColor(Color::White);
    ghost.setFillColor(Color(255, 255, 255, 24));
    ghost.setOutlineThickness(1.2f);
    ghost.setOutlineColor(Color(220, 245, 255, 180));
}

void AimGuide::set(Vector2f start, Vector2f collision, Vector2f expectedEnd,
                   bool targetHit, float radius) {
    hasTarget = targetHit;
    guideline.clear();
    expectedPath.clear();
    // Garis merah: garis bidik dari bola putih menuju titik tumbukan.
    guideline.append(Vertex(start, Color(245, 65, 65, 225)));
    guideline.append(Vertex(collision, Color(245, 65, 65, 225)));

    // Titik pink: lokasi kontak bola putih dengan bola sasaran.
    collisionDot.setPosition(collision);

    // Garis kuning: perkiraan lintasan bola sasaran setelah tumbukan.
    if (hasTarget) {
        Vector2f center = collision;
        // Garis dimulai sedikit setelah titik kontak agar tampak keluar dari bola.
        expectedPath.append(Vertex(center, Color(255, 225, 70, 235)));
        expectedPath.append(Vertex(expectedEnd, Color(255, 225, 70, 235)));
    }

    ghost.setRadius(radius);
    ghost.setOrigin(radius, radius);
    ghost.setPosition(collision);
}

void AimGuide::render(RenderWindow& window) {
    window.draw(guideline);
    if (hasTarget) {
        window.draw(expectedPath);
        window.draw(collisionDot);
    }
}
