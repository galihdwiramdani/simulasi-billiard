
#include "GameHud.hpp"
#include "Constants.hpp"
#include "Theme.hpp"

using namespace sf;

static const float SWITCH_X = 610.0f;
static const float SWITCH_Y = 19.0f;
static const float SWITCH_W = 52.0f;
static const float SWITCH_H = 26.0f;


GameHud::GameHud() {
    guideOn = true;
    hintOn = true;
    shots = 0;
    elapsed = 0.0f;

    btnMenu = Ui::Button(
        18.0f, 10.0f, 48.0f, 44.0f,
        "<", Ui::Button::STYLE_DARK, 26
    );

    btnReset = Ui::Button(
        76.0f, 10.0f, 150.0f, 44.0f,
        "Susun Ulang", Ui::Button::STYLE_ORANGE, 17
    );

    btnFullscreen = Ui::Button(
        704.0f, 10.0f, 82.0f, 44.0f,
        "FULL", Ui::Button::STYLE_BLUE, 15
    );
}


void GameHud::configure(bool guideVisible, bool hintVisible) {
    guideOn = guideVisible;
    hintOn = hintVisible;
}

void GameHud::resetStats() {
    shots = 0;
    elapsed = 0.0f;
}

void GameHud::addShot() {
    ++shots;
}

void GameHud::update(float dt) {
    elapsed += dt;
}

bool GameHud::isGuideOn() const {
    return guideOn;
}


HudAction GameHud::handleClick(Vector2f p) {

    if (btnMenu.contains(p))
        return HUD_MENU;

    if (btnReset.contains(p))
        return HUD_RESET;

    if (btnFullscreen.contains(p))
        return HUD_FULLSCREEN;

    if (Ui::contains(
        p,
        SWITCH_X - 8.0f,
        8.0f,
        SWITCH_W + 16.0f,
        48.0f
    )) {
        guideOn = !guideOn;
        return HUD_HANDLED;
    }

    return HUD_NONE;
}


static void panelSamping(RenderWindow& window, float x) {

    Ui::drawRounded(
        window,
        x,
        PANEL_Y,
        PANEL_W,
        PANEL_H,
        14.0f,
        Theme::PANEL,
        2.0f,
        Theme::PANEL_EDGE
    );
}


void GameHud::render(
    RenderWindow& window,
    Vector2f mouse,
    bool idle,
    bool charging,
    const GameRules& rules,
    const std::vector<PoolBall>& balls
) {

    
    Ui::drawGradient(
        window,
        0.0f, 0.0f,
        WINDOW_WIDTH, WINDOW_HEIGHT,
        Theme::BG_TOP,
        Theme::BG_BOTTOM
    );

    Ui::drawGradient(
        window,
        0.0f, 0.0f,
        WINDOW_WIDTH, HUD_HEIGHT,
        Color(30, 32, 56),
        Color(20, 22, 40)
    );

    Ui::drawLine(
        window,
        Vector2f(0.0f, HUD_HEIGHT),
        Vector2f(WINDOW_WIDTH, HUD_HEIGHT),
        2.0f,
        Color(60, 64, 98)
    );

   
    btnMenu.render(window, mouse);
    btnReset.render(window, mouse);
    btnFullscreen.render(window, mouse);

    float cx = WINDOW_WIDTH / 2.0f;

    
    if (rules.isOver()) {

        Ui::drawText(
            window,
            rules.getWinner() == 1 ? "KAMU MENANG!" : "KAMU KALAH!",
            cx, 22.0f, 20,
            rules.getWinner() == 1
                ? Theme::ACCENT_GOLD
                : Theme::BUSY_ORANGE,
            Ui::ALIGN_CENTER
        );

        Ui::drawText(
            window,
            rules.getMessage(),
            cx, 46.0f, 13,
            Theme::TEXT_MUTED,
            Ui::ALIGN_CENTER
        );

    }
    else {

        Ui::drawText(
            window,
            "SOLO 8-BALL POOL",
            cx, 22.0f, 20,
            Color(110, 210, 255),
            Ui::ALIGN_CENTER
        );

        std::string status;

        if (charging) {
            status = "Mengatur tenaga";
        }
        else if (!idle) {
            status = "Bola bergerak";
        }
        else if (rules.remaining(0, balls) == 0) {
            status = "Bidik bola 8 langsung untuk menang!";
        }
        else {
            status = "Masukkan bola target (hindari bidik bola 8)";
        }

        Color statusColor =
            charging ? Theme::ACCENT_GOLD :
            (!idle ? Theme::BUSY_ORANGE : Theme::OK_GREEN);

        Ui::drawText(
            window,
            status,
            cx, 46.0f, 13,
            statusColor,
            Ui::ALIGN_CENTER
        );
    }

   
    Ui::drawText(
        window,
        "GARIS BIDIK",
        SWITCH_X - 10.0f,
        32.0f,
        12,
        Theme::TEXT_MUTED,
        Ui::ALIGN_RIGHT
    );

    Ui::drawSwitch(
        window,
        SWITCH_X,
        SWITCH_Y,
        SWITCH_W,
        SWITCH_H,
        guideOn
    );

 
    panelSamping(window, LEFT_PANEL_X);
    panelSamping(window, RIGHT_PANEL_X);

    float lx = LEFT_PANEL_X + PANEL_W / 2.0f;
    float rx = RIGHT_PANEL_X + PANEL_W / 2.0f;

  
    Ui::drawText(
        window,
        "TENAGA",
        lx, 98.0f, 12,
        Theme::TEXT_MUTED,
        Ui::ALIGN_CENTER
    );

   
    Ui::drawText(
        window,
        "PEMAIN",
        rx, 98.0f, 12,
        Theme::TEXT_MUTED,
        Ui::ALIGN_CENTER
    );

    Ui::drawText(
        window,
        "1",
        rx, 128.0f, 32,
        Color(110, 190, 255),
        Ui::ALIGN_CENTER
    );

    Ui::drawLine(
        window,
        Vector2f(RIGHT_PANEL_X + 14.0f, 154.0f),
        Vector2f(RIGHT_PANEL_X + PANEL_W - 14.0f, 154.0f),
        1.5f,
        Theme::PANEL_EDGE
    );

   
    Ui::drawText(
        window,
        "SISA BOLA",
        rx, 177.0f, 12,
        Theme::TEXT_MUTED,
        Ui::ALIGN_CENTER
    );

    Ui::drawText(
        window,
        "TARGET",
        rx, 193.0f, 12,
        Theme::TEXT_MUTED,
        Ui::ALIGN_CENTER
    );

    Ui::drawText(
        window,
        Ui::toText(rules.remaining(0, balls)),
        rx, 228.0f, 30,
        Theme::TEXT,
        Ui::ALIGN_CENTER
    );

    
    Ui::drawText(
        window,
        "TEMBAKAN",
        rx, 274.0f, 12,
        Theme::TEXT_MUTED,
        Ui::ALIGN_CENTER
    );

    Ui::drawText(
        window,
        Ui::toText(shots),
        rx, 297.0f, 21,
        Theme::TEXT,
        Ui::ALIGN_CENTER
    );

   
    Ui::drawText(
        window,
        "WAKTU",
        rx, 350.0f, 12,
        Theme::TEXT_MUTED,
        Ui::ALIGN_CENTER
    );

    Ui::drawText(
        window,
        Ui::timeText(elapsed),
        rx, 374.0f, 18,
        Theme::TEXT,
        Ui::ALIGN_CENTER
    );

    
    if (!rules.getMessage().empty()) {

        Ui::drawText(
            window,
            rules.getMessage(),
            cx, 462.0f, 13,
            rules.wasFoul()
                ? Theme::BUSY_ORANGE
                : Theme::ACCENT_GOLD,
            Ui::ALIGN_CENTER
        );

    }
    else if (hintOn) {

        Ui::drawText(
            window,
            "Gerak mouse: bidik | Tahan klik kiri dan tarik mundur: atur tenaga | Lepas: pukul",
            cx, 462.0f, 12,
            Theme::TEXT_MUTED,
            Ui::ALIGN_CENTER
        );
    }
}


void GameHud::renderGameOver(
    RenderWindow& window,
    int winner
) {

   
    RectangleShape overlay(
        Vector2f(WINDOW_WIDTH, WINDOW_HEIGHT)
    );

    overlay.setFillColor(
        Color(0, 0, 0, 175)
    );

    window.draw(overlay);

    float cx = WINDOW_WIDTH / 2.0f;


    Ui::drawRounded(
        window,
        cx - 190.0f,
        170.0f,
        380.0f,
        160.0f,
        16.0f,
        Theme::PANEL,
        3.0f,
        Color(110, 210, 255)
    );

   
    if (winner == 1) {

        Ui::drawText(
            window,
            "SELAMAT!",
            cx, 204.0f, 20,
            Theme::ACCENT_GOLD,
            Ui::ALIGN_CENTER
        );

        Ui::drawText(
            window,
            "KAMU MENANG!",
            cx, 248.0f, 29,
            Theme::OK_GREEN,
            Ui::ALIGN_CENTER
        );

        Ui::drawText(
            window,
            "Bola 8 berhasil dimasukkan!",
            cx, 285.0f, 13,
            Theme::TEXT_MUTED,
            Ui::ALIGN_CENTER
        );

    }

    
    else {

        Ui::drawText(
            window,
            "PERMAINAN BERAKHIR",
            cx, 204.0f, 18,
            Theme::TEXT_MUTED,
            Ui::ALIGN_CENTER
        );

        Ui::drawText(
            window,
            "KAMU KALAH!",
            cx, 248.0f, 29,
            Theme::BUSY_ORANGE,
            Ui::ALIGN_CENTER
        );

        Ui::drawText(
            window,
            "Bola 8 sengaja dibidik sebelum target habis.",
            cx, 285.0f, 13,
            Theme::TEXT_MUTED,
            Ui::ALIGN_CENTER
        );
    }

    Ui::drawText(
        window,
        "Tekan R atau Susun Ulang untuk bermain lagi",
        cx, 310.0f, 12,
        Theme::TEXT_MUTED,
        Ui::ALIGN_CENTER
    );
}
