#include "TableArena.hpp"
#include "Constants.hpp"
#include "Ui.hpp"
#include <cmath>
using namespace sf;

static Uint8 campur(int a, int b, float t) {
    return (Uint8)(a + (b - a) * t);
}

TableArena::TableArena() {
    buildTable();
}

void TableArena::buildCloth() {
    const int NX = 20;
    const int NY = 12;

    cloth.setPrimitiveType(Quads);
    cloth.clear();

    for (int j = 0; j < NY; j++) {
        for (int i = 0; i < NX; i++) {
            int  sudutI[4] = { i, i + 1, i + 1, i };
            int  sudutJ[4] = { j, j, j + 1, j + 1 };

            for (int k = 0; k < 4; k++) {
                float u = (sudutI[k] / (float)NX - 0.5f) * 2.0f;
                float v = (sudutJ[k] / (float)NY - 0.5f) * 2.0f;

                float d = std::sqrt(u * u * 0.55f + v * v * 0.9f);
                if (d > 1.0f) d = 1.0f;
                d = d * d;

                Color c(campur(6, 0, d), campur(196, 118, d), campur(248, 186, d));

                cloth.append(Vertex(Vector2f(TABLE_X + TABLE_WIDTH * sudutI[k] / NX,
                                             TABLE_Y + TABLE_HEIGHT * sudutJ[k] / NY), c));
            }
        }
    }
}

void TableArena::buildTable() {

    float X = TABLE_X, Y = TABLE_Y, W = TABLE_WIDTH, H = TABLE_HEIGHT;
    float T = CUSHION_THICKNESS;

    buildCloth();

    cushions.clear();
    cushions.push_back(Cushion(Vector2f(X - T, Y - T), W + 2 * T, T));
    cushions.push_back(Cushion(Vector2f(X - T, Y + H), W + 2 * T, T));
    cushions.push_back(Cushion(Vector2f(X - T, Y - T), T, H + 2 * T));
    cushions.push_back(Cushion(Vector2f(X + W, Y - T), T, H + 2 * T));

    pockets.clear();
    pockets.push_back(Pocket(Vector2f(X, Y),             POCKET_RADIUS));
    pockets.push_back(Pocket(Vector2f(X + W, Y),         POCKET_RADIUS));
    pockets.push_back(Pocket(Vector2f(X, Y + H),         POCKET_RADIUS));
    pockets.push_back(Pocket(Vector2f(X + W, Y + H),     POCKET_RADIUS));
    pockets.push_back(Pocket(Vector2f(X + W / 2, Y),     POCKET_RADIUS));
    pockets.push_back(Pocket(Vector2f(X + W / 2, Y + H), POCKET_RADIUS));
}

void TableArena::drawDiamonds(RenderWindow& window) {
    float X = TABLE_X, Y = TABLE_Y, W = TABLE_WIDTH, H = TABLE_HEIGHT;
    float off = CUSHION_THICKNESS + RAIL_THICKNESS / 2.0f;

    CircleShape berlian;
    berlian.setRadius(3.2f);
    berlian.setPointCount(4);
    berlian.setOrigin(3.2f, 3.2f);
    berlian.setFillColor(Color(236, 236, 242));

    int panjang[6] = { 1, 2, 3, 5, 6, 7 };
    for (int i = 0; i < 6; i++) {
        float px = X + W * panjang[i] / 8.0f;
        berlian.setPosition(px, Y - off);
        window.draw(berlian);
        berlian.setPosition(px, Y + H + off);
        window.draw(berlian);
    }

    for (int i = 1; i <= 3; i++) {
        float py = Y + H * i / 4.0f;
        berlian.setPosition(X - off, py);
        window.draw(berlian);
        berlian.setPosition(X + W + off, py);
        window.draw(berlian);
    }
}

void TableArena::render(RenderWindow& window) {
    float X = TABLE_X, Y = TABLE_Y, W = TABLE_WIDTH, H = TABLE_HEIGHT;
    float T = CUSHION_THICKNESS;
    float R = RAIL_THICKNESS;
    float luar = T + R;

    Ui::drawRounded(window, X - luar - 2, Y - luar + 6, W + 2 * luar + 4, H + 2 * luar + 4,
                    20.0f, Color(0, 0, 0, 110));

    Ui::drawRounded(window, X - luar, Y - luar, W + 2 * luar, H + 2 * luar,
                    18.0f, Color(54, 56, 70), 2.0f, Color(98, 100, 120));

    Ui::drawRounded(window, X - T - 2, Y - T - 2, W + 2 * T + 4, H + 2 * T + 4,
                    6.0f, Color(10, 40, 70));

    window.draw(cloth);

    for (size_t i = 0; i < cushions.size(); i++) cushions[i].render(window);

    Ui::drawGradient(window, X - T, Y - T, W + 2 * T, 5.0f, Color(255, 255, 255, 40), Color(255, 255, 255, 0));
    Ui::drawGradient(window, X - T, Y + H + T - 5.0f, W + 2 * T, 5.0f, Color(0, 0, 0, 0), Color(0, 0, 0, 60));

    Color hidung(58, 170, 236);
    Ui::drawLine(window, Vector2f(X, Y), Vector2f(X + W, Y), 2.0f, hidung);
    Ui::drawLine(window, Vector2f(X, Y + H), Vector2f(X + W, Y + H), 2.0f, hidung);
    Ui::drawLine(window, Vector2f(X, Y), Vector2f(X, Y + H), 2.0f, hidung);
    Ui::drawLine(window, Vector2f(X + W, Y), Vector2f(X + W, Y + H), 2.0f, hidung);

    float garisX = X + 0.25f * W;
    Ui::drawLine(window, Vector2f(garisX, Y + 2.0f), Vector2f(garisX, Y + H - 2.0f), 1.5f, Color(255, 255, 255, 38));

    CircleShape titik;
    titik.setRadius(2.2f);
    titik.setOrigin(2.2f, 2.2f);
    titik.setPosition(X + 0.65f * W, Y + H / 2.0f);
    titik.setFillColor(Color(255, 255, 255, 70));
    window.draw(titik);

    for (size_t i = 0; i < pockets.size(); i++) pockets[i].render(window);

    drawDiamonds(window);
}

const std::vector<Cushion>& TableArena::getCushions() const { return cushions; }
const std::vector<Pocket>&  TableArena::getPockets()  const { return pockets; }
