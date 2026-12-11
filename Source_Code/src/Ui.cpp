#include "Ui.hpp"
#include "Constants.hpp"
#include <cmath>
#include <algorithm>
#include <cstdio>
using namespace sf;

namespace Ui {

static Font* gFont   = 0;
static bool  gFontOk = false;

bool loadFont() {
    if (gFont == 0) gFont = new Font();

    const char* kandidat[] = {
        "font.ttf",
        "C:/Windows/Fonts/arialbd.ttf",
        "C:/Windows/Fonts/segoeuib.ttf",
        "C:/Windows/Fonts/verdanab.ttf",
        "C:/Windows/Fonts/arial.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",
        "/Library/Fonts/Arial Bold.ttf"
    };

    for (int i = 0; i < 7; i++) {
        if (gFont->loadFromFile(kandidat[i])) {
            gFontOk = true;
            return true;
        }
    }
    gFontOk = false;
    return false;
}

static void siapkanTeks(Text& t, const std::string& teks, unsigned int ukuran,
                        const Color& warna) {
    t.setFont(*gFont);
    t.setString(teks);
    t.setCharacterSize(ukuran);
    t.setFillColor(warna);
}

float textWidth(const std::string& teks, unsigned int ukuran) {
    if (!gFontOk) return 0.0f;
    Text t;
    siapkanTeks(t, teks, ukuran, Color::White);
    return t.getLocalBounds().width;
}

void drawText(RenderWindow& window, const std::string& teks, float x, float y,
              unsigned int ukuran, const Color& warna, Align rata) {
    if (!gFontOk) return;

    Text t;
    siapkanTeks(t, teks, ukuran, warna);

    FloatRect b = t.getLocalBounds();
    float px = x - b.left;
    if (rata == ALIGN_CENTER) px = x - b.left - b.width / 2.0f;
    if (rata == ALIGN_RIGHT)  px = x - b.left - b.width;

    t.setPosition(px, y - 0.64f * ukuran);
    window.draw(t);
}

void drawGradient(RenderWindow& window, float x, float y, float w, float h,
                  const Color& atas, const Color& bawah) {
    VertexArray va(Quads);
    va.append(Vertex(Vector2f(x, y),         atas));
    va.append(Vertex(Vector2f(x + w, y),     atas));
    va.append(Vertex(Vector2f(x + w, y + h), bawah));
    va.append(Vertex(Vector2f(x, y + h),     bawah));
    window.draw(va);
}

void drawRounded(RenderWindow& window, float x, float y, float w, float h,
                 float r, const Color& isi, float garis, const Color& warnaGaris) {
    const int SEG = 6;
    if (r > w / 2.0f) r = w / 2.0f;
    if (r > h / 2.0f) r = h / 2.0f;

    ConvexShape s;
    s.setPointCount(4 * (SEG + 1));

    float cx[4] = { x + r, x + w - r, x + w - r, x + r };
    float cy[4] = { y + r, y + r, y + h - r, y + h - r };
    float awal[4] = { PI, 1.5f * PI, 0.0f, 0.5f * PI };

    int idx = 0;
    for (int k = 0; k < 4; k++) {
        for (int i = 0; i <= SEG; i++) {
            float a = awal[k] + (PI / 2.0f) * i / SEG;
            s.setPoint(idx++, Vector2f(cx[k] + r * std::cos(a), cy[k] + r * std::sin(a)));
        }
    }

    s.setFillColor(isi);
    if (garis != 0.0f) {
        s.setOutlineThickness(garis);
        s.setOutlineColor(warnaGaris);
    }
    window.draw(s);
}

void drawLine(RenderWindow& window, Vector2f a, Vector2f b, float tebal,
              const Color& warna) {
    float dx = b.x - a.x;
    float dy = b.y - a.y;
    float l  = std::sqrt(dx * dx + dy * dy);
    if (l < 0.0001f) return;

    Vector2f n(-dy / l * tebal / 2.0f, dx / l * tebal / 2.0f);

    VertexArray va(Quads);
    va.append(Vertex(a + n, warna));
    va.append(Vertex(b + n, warna));
    va.append(Vertex(b - n, warna));
    va.append(Vertex(a - n, warna));
    window.draw(va);
}

void drawCue(RenderWindow& window, Vector2f ujung, Vector2f arahBelakang,
             float panjang, float lebarUjung, float lebarPangkal, bool bayangan) {

    Vector2f n(-arahBelakang.y, arahBelakang.x);

    const int JUMLAH = 5;
    const float batas[JUMLAH + 1] = { 0.0f, 0.03f, 0.07f, 0.68f, 0.71f, 1.0f };
    const Color warna[JUMLAH] = {
        Color(70, 140, 215),
        Color(238, 238, 238),
        Color(228, 188, 122),
        Color(215, 170, 70),
        Color(74, 42, 24)
    };

    Vector2f geser(0.0f, 0.0f);
    if (bayangan) geser = Vector2f(3.0f, 4.0f);

    VertexArray va(Quads);
    for (int i = 0; i < JUMLAH; i++) {
        float s0 = batas[i];
        float s1 = batas[i + 1];
        float w0 = (lebarUjung + (lebarPangkal - lebarUjung) * s0) / 2.0f;
        float w1 = (lebarUjung + (lebarPangkal - lebarUjung) * s1) / 2.0f;

        Vector2f p0 = ujung + arahBelakang * (panjang * s0) + geser;
        Vector2f p1 = ujung + arahBelakang * (panjang * s1) + geser;

        Color c = warna[i];
        if (bayangan) c = Color(0, 0, 0, 70);

        Color atas = c;
        Color bawah = c;
        if (!bayangan) {
            atas   = Color((Uint8)std::min(255, c.r + 25), (Uint8)std::min(255, c.g + 25), (Uint8)std::min(255, c.b + 25));
            bawah  = Color((Uint8)(c.r * 0.78f), (Uint8)(c.g * 0.78f), (Uint8)(c.b * 0.78f));
        }

        va.append(Vertex(p0 + n * w0, atas));
        va.append(Vertex(p1 + n * w1, atas));
        va.append(Vertex(p1 - n * w1, bawah));
        va.append(Vertex(p0 - n * w0, bawah));
    }
    window.draw(va);
}

void drawCheckbox(RenderWindow& window, float x, float y, bool aktif, bool hover) {
    Color isi = aktif ? Color(46, 170, 90) : Color(36, 38, 60);
    Color garis = hover ? Color(190, 170, 255) : Color(110, 90, 160);

    drawRounded(window, x, y, 24.0f, 24.0f, 5.0f, isi, 2.0f, garis);

    if (aktif) {
        drawLine(window, Vector2f(x + 6.0f, y + 12.5f), Vector2f(x + 10.5f, y + 17.5f), 3.0f, Color::White);
        drawLine(window, Vector2f(x + 10.5f, y + 17.5f), Vector2f(x + 18.5f, y + 7.0f), 3.0f, Color::White);
    }
}

void drawSwitch(RenderWindow& window, float x, float y, float w, float h, bool aktif) {
    Color jalur = aktif ? Color(70, 90, 235) : Color(70, 72, 95);
    drawRounded(window, x, y, w, h, h / 2.0f, jalur);

    float r  = h / 2.0f - 3.0f;
    float kx = aktif ? (x + w - h / 2.0f) : (x + h / 2.0f);

    CircleShape knob;
    knob.setRadius(r);
    knob.setOrigin(r, r);
    knob.setPosition(kx, y + h / 2.0f);
    knob.setFillColor(Color(245, 245, 255));
    window.draw(knob);
}

bool contains(Vector2f p, float x, float y, float w, float h) {
    return p.x >= x && p.x <= x + w && p.y >= y && p.y <= y + h;
}

std::string toText(int nilai) {
    char buf[32];
    std::sprintf(buf, "%d", nilai);
    return std::string(buf);
}

std::string timeText(float detik) {
    int total = (int)detik;
    char buf[32];
    std::sprintf(buf, "%02d:%02d", total / 60, total % 60);
    return std::string(buf);
}

Button::Button() {
    x = y = w = h = 0.0f;
    style = STYLE_DARK;
    ukuran = 20;
    ikonPutar = false;
}

Button::Button(float px, float py, float pw, float ph, const std::string& teks,
               Style s, unsigned int fontSize, bool play) {
    x = px; y = py; w = pw; h = ph;
    label = teks;
    style = s;
    ukuran = fontSize;
    ikonPutar = play;
}

bool Button::contains(Vector2f p) const {
    return Ui::contains(p, x, y, w, h);
}

static Uint8 naik(int v, int d) {
    v += d;
    if (v > 255) v = 255;
    return (Uint8)v;
}

void Button::render(RenderWindow& window, Vector2f mouse) const {
    Color muka, dasar;
    switch (style) {
        case STYLE_GREEN:  muka = Color(34, 160, 76);  dasar = Color(18, 104, 48); break;
        case STYLE_ORANGE: muka = Color(216, 122, 24); dasar = Color(148, 80, 10); break;
        case STYLE_BLUE:   muka = Color(42, 124, 205); dasar = Color(24, 80, 150); break;
        default:           muka = Color(58, 60, 84);   dasar = Color(32, 33, 50);  break;
    }

    bool hover = contains(mouse);
    if (hover) muka = Color(naik(muka.r, 22), naik(muka.g, 22), naik(muka.b, 22));

    const float TEBAL = 5.0f;
    float lift = hover ? 1.0f : 0.0f;

    drawRounded(window, x, y + TEBAL - lift, w, h - TEBAL + lift, 10.0f, dasar);
    drawRounded(window, x, y - lift, w, h - TEBAL, 10.0f, muka);
    drawRounded(window, x + 3.0f, y + 2.0f - lift, w - 6.0f, (h - TEBAL) * 0.42f, 8.0f, Color(255, 255, 255, 28));

    float cy = y - lift + (h - TEBAL) / 2.0f;
    float cx = x + w / 2.0f;

    if (ikonPutar) {
        float tw = textWidth(label, ukuran);
        float ix = cx - tw / 2.0f - 26.0f;

        CircleShape segitiga;
        segitiga.setRadius(9.0f);
        segitiga.setPointCount(3);
        segitiga.setOrigin(9.0f, 9.0f);
        segitiga.setRotation(90.0f);
        segitiga.setPosition(ix, cy);
        segitiga.setFillColor(Color::White);
        window.draw(segitiga);

        drawText(window, label, cx + 12.0f, cy, ukuran, Color::White, ALIGN_CENTER);
    } else {
        drawText(window, label, cx, cy, ukuran, Color::White, ALIGN_CENTER);
    }
}

}
