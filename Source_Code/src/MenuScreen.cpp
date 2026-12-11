#include "MenuScreen.hpp"
#include "Constants.hpp"
#include "Theme.hpp"
#include <cmath>
using namespace sf;

static const float KARTU_X = 120.0f;
static const float KARTU_Y = 84.0f;
static const float KARTU_W = 560.0f;
static const float KARTU_H = 320.0f;

MenuScreen::MenuScreen() {
    page      = PAGE_MAIN;
    time      = 0.0f;
    hideGuide = false;
    showHint  = true;

    unsigned int seed = 12345u;
    for (int i = 0; i < 80; i++) {
        Star s;
        seed = seed * 1103515245u + 12345u;
        s.x = (float)((seed >> 8) % (unsigned int)WINDOW_WIDTH);
        seed = seed * 1103515245u + 12345u;
        s.y = (float)((seed >> 8) % (unsigned int)WINDOW_HEIGHT);
        seed = seed * 1103515245u + 12345u;
        s.r = 0.6f + (float)((seed >> 8) % 100) / 100.0f * 1.2f;
        seed = seed * 1103515245u + 12345u;
        s.phase = (float)((seed >> 8) % 628) / 100.0f;
        stars.push_back(s);
    }

    btnSolo  = Ui::Button(220.0f, 214.0f, 360.0f, 56.0f, "Main Solo", Ui::Button::STYLE_GREEN, 24, true);
    btnHelp  = Ui::Button(220.0f, 282.0f, 360.0f, 56.0f, "Cara Bermain", Ui::Button::STYLE_ORANGE, 22);
    btnQuit  = Ui::Button(220.0f, 350.0f, 360.0f, 56.0f, "Keluar",       Ui::Button::STYLE_ORANGE, 22);
    btnStart = Ui::Button(KARTU_X + 24.0f, KARTU_Y + 238.0f, KARTU_W - 48.0f, 56.0f,
                          "Mulai Bermain", Ui::Button::STYLE_GREEN, 26, true);
    btnBack  = Ui::Button(KARTU_X + 24.0f, KARTU_Y + 238.0f, KARTU_W - 48.0f, 56.0f,
                          "Kembali", Ui::Button::STYLE_BLUE, 24);
}

void MenuScreen::showMain() { page = PAGE_MAIN; }

bool MenuScreen::goBack() {
    if (page == PAGE_MAIN) return false;
    page = PAGE_MAIN;
    return true;
}

void MenuScreen::update(float dt) { time += dt; }

bool MenuScreen::isGuideHidden() const { return hideGuide; }
bool MenuScreen::isHintShown()   const { return showHint; }

MenuAction MenuScreen::handleClick(Vector2f p) {

    if (page == PAGE_MAIN) {
        if (btnSolo.contains(p)) { page = PAGE_OPTIONS; return MENU_NONE; }
        if (btnHelp.contains(p)) { page = PAGE_HELP;    return MENU_NONE; }
        if (btnQuit.contains(p)) { return MENU_QUIT; }
    }
    else if (page == PAGE_OPTIONS) {
        if (btnStart.contains(p)) return MENU_START;

        if (Ui::contains(p, KARTU_X + KARTU_W - 46.0f, KARTU_Y + 10.0f, 36.0f, 36.0f)) {
            page = PAGE_MAIN;
            return MENU_NONE;
        }
        if (Ui::contains(p, KARTU_X + 28.0f, KARTU_Y + 92.0f, 400.0f, 36.0f)) hideGuide = !hideGuide;
        if (Ui::contains(p, KARTU_X + 28.0f, KARTU_Y + 142.0f, 400.0f, 36.0f)) showHint = !showHint;
    }
    else {
        if (btnBack.contains(p)) page = PAGE_MAIN;
        if (Ui::contains(p, KARTU_X + KARTU_W - 46.0f, KARTU_Y + 10.0f, 36.0f, 36.0f)) page = PAGE_MAIN;
    }
    return MENU_NONE;
}

void MenuScreen::renderBackground(RenderWindow& window) {
    Ui::drawGradient(window, 0.0f, 0.0f, WINDOW_WIDTH, WINDOW_HEIGHT, Theme::BG_TOP, Theme::BG_BOTTOM);

    CircleShape cahaya;
    cahaya.setPointCount(60);
    float r = 250.0f;
    cahaya.setRadius(r);
    cahaya.setOrigin(r, r);
    cahaya.setPosition(WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT * 0.62f);
    cahaya.setFillColor(Color(90, 50, 190, 28));
    window.draw(cahaya);

    CircleShape bintang;
    bintang.setPointCount(8);
    for (size_t i = 0; i < stars.size(); i++) {
        float kedip = 0.5f + 0.5f * std::sin(time * 1.6f + stars[i].phase);
        bintang.setRadius(stars[i].r);
        bintang.setOrigin(stars[i].r, stars[i].r);
        bintang.setPosition(stars[i].x, stars[i].y);
        bintang.setFillColor(Color(200, 210, 255, (Uint8)(60 + 150 * kedip)));
        window.draw(bintang);
    }
}

void MenuScreen::renderMain(RenderWindow& window, Vector2f mouse) {
    float cx = WINDOW_WIDTH / 2.0f;

    Ui::drawText(window, "8 BALL", cx, 62.0f + 4.0f, 50, Color(80, 50, 150), Ui::ALIGN_CENTER);
    Ui::drawText(window, "8 BALL", cx, 62.0f, 50, Color(205, 185, 255), Ui::ALIGN_CENTER);

    Ui::drawText(window, "BILLIARD", cx, 126.0f + 5.0f, 62, Color(160, 80, 14), Ui::ALIGN_CENTER);
    Ui::drawText(window, "BILLIARD", cx, 126.0f, 62, Color(255, 168, 80), Ui::ALIGN_CENTER);

    Ui::drawText(window, "SIMULASI SATU PEMAIN", cx, 180.0f, 13, Theme::TEXT_MUTED, Ui::ALIGN_CENTER);

    btnSolo.render(window, mouse);
    btnHelp.render(window, mouse);
    btnQuit.render(window, mouse);

    Ui::drawText(window, "Satu pemain: masukkan semua bola ke dalam lubang",
                 cx, 432.0f, 13, Theme::TEXT_MUTED, Ui::ALIGN_CENTER);
    Ui::drawText(window, "Kelompok DPBO  -  Galih, Kaysa, Alya", cx, 454.0f, 12,
                 Color(110, 114, 150), Ui::ALIGN_CENTER);
}

static void kartu(RenderWindow& window, float x, float y, float w, float h) {
    Ui::drawRounded(window, x, y + 6.0f, w, h, 16.0f, Color(0, 0, 0, 100));
    Ui::drawRounded(window, x, y, w, h, 16.0f, Color(27, 28, 46), 2.0f, Color(62, 66, 98));
}

void MenuScreen::renderOptions(RenderWindow& window, Vector2f mouse) {
    kartu(window, KARTU_X, KARTU_Y, KARTU_W, KARTU_H);

    Ui::drawText(window, "Main Solo", KARTU_X + KARTU_W / 2.0f, KARTU_Y + 32.0f, 26,
                 Theme::TEXT, Ui::ALIGN_CENTER);
    Ui::drawText(window, "X", KARTU_X + KARTU_W - 28.0f, KARTU_Y + 28.0f, 24,
                 Theme::TEXT_MUTED, Ui::ALIGN_CENTER);

    float bx = KARTU_X + 32.0f;

    bool h1 = Ui::contains(mouse, KARTU_X + 28.0f, KARTU_Y + 92.0f, 400.0f, 36.0f);
    bool h2 = Ui::contains(mouse, KARTU_X + 28.0f, KARTU_Y + 142.0f, 400.0f, 36.0f);

    Ui::drawCheckbox(window, bx, KARTU_Y + 98.0f, hideGuide, h1);
    Ui::drawText(window, "Sembunyikan Garis Bidik", bx + 40.0f, KARTU_Y + 110.0f, 19, Theme::TEXT);

    Ui::drawCheckbox(window, bx, KARTU_Y + 148.0f, showHint, h2);
    Ui::drawText(window, "Tampilkan Petunjuk Kontrol", bx + 40.0f, KARTU_Y + 160.0f, 19, Theme::TEXT);

    Ui::drawText(window, "Main sendiri dan selesaikan tantangan dengan memasukkan semua bola.",
                 KARTU_X + KARTU_W / 2.0f, KARTU_Y + 206.0f, 13, Theme::TEXT_MUTED, Ui::ALIGN_CENTER);

    btnStart.render(window, mouse);
}

void MenuScreen::renderHelp(RenderWindow& window, Vector2f mouse) {
    kartu(window, KARTU_X, KARTU_Y, KARTU_W, KARTU_H);

    Ui::drawText(window, "Cara Bermain", KARTU_X + KARTU_W / 2.0f, KARTU_Y + 32.0f, 26,
                 Theme::TEXT, Ui::ALIGN_CENTER);
    Ui::drawText(window, "X", KARTU_X + KARTU_W - 28.0f, KARTU_Y + 28.0f, 24,
                 Theme::TEXT_MUTED, Ui::ALIGN_CENTER);

    const char* baris[5] = {
        "1.  Gerakkan mouse untuk mengatur arah bidik bola putih.",
        "2.  Tahan klik kiri lalu tarik mundur untuk mengatur tenaga.",
        "3.  Lepaskan klik untuk memukul bola.",
        "4.  Masukkan semua bola warna ke dalam enam lubang meja.",
        "5.  Jika bola putih masuk, bola dikembalikan. R: ulang  Esc: menu"
    };

    for (int i = 0; i < 5; i++) {
        Ui::drawText(window, baris[i], KARTU_X + 36.0f, KARTU_Y + 96.0f + i * 28.0f, 14, Theme::TEXT);
    }

    btnBack.render(window, mouse);
}

void MenuScreen::render(RenderWindow& window, Vector2f mouse) {
    renderBackground(window);

    if (page == PAGE_MAIN)         renderMain(window, mouse);
    else if (page == PAGE_OPTIONS) renderOptions(window, mouse);
    else                           renderHelp(window, mouse);
}
