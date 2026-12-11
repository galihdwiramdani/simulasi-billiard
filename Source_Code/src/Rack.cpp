#include "Rack.hpp"
#include "Constants.hpp"
#include <cmath>
using namespace sf;

static Color warnaBola(int nomor) {
    int dasar = (nomor > 8) ? nomor - 8 : nomor;
    switch (dasar) {
        case 1: return Color(255, 215, 0);
        case 2: return Color(0, 60, 170);
        case 3: return Color(210, 30, 30);
        case 4: return Color(100, 40, 140);
        case 5: return Color(255, 120, 0);
        case 6: return Color(0, 60, 25);
        case 7: return Color(120, 20, 30);
        default: return Color(20, 20, 20);
    }
}

void buildRack(std::vector<PoolBall>& balls) {
    balls.clear();

    float tengahY = TABLE_Y + TABLE_HEIGHT / 2.0f;

    balls.push_back(PoolBall(BALL_RADIUS,
                             Vector2f(TABLE_X + 0.25f * TABLE_WIDTH, tengahY),
                             Color::White));

    const int urutan[15] = {
        1,
        9, 2,
        10, 8, 3,
        11, 4, 12, 5,
        6, 13, 7, 14, 15
    };

    float rackX = TABLE_X + 0.65f * TABLE_WIDTH;
    float stepX = std::sqrt(3.0f) * BALL_RADIUS + RACK_GAP;
    float stepY = 2.0f * BALL_RADIUS + RACK_GAP;
    int   idx   = 0;

    for (int row = 0; row < 5; row++) {
        for (int i = 0; i <= row; i++) {
            float x = rackX + row * stepX;
            float y = tengahY + (i - row / 2.0f) * stepY;

            int  nomor   = urutan[idx++];
            bool striped = (nomor >= 9);

            balls.push_back(PoolBall(BALL_RADIUS, Vector2f(x, y),
                                     warnaBola(nomor), striped, nomor));
        }
    }
}
