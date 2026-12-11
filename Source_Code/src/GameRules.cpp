
#include "GameRules.hpp"
#include "Constants.hpp"

using namespace sf;

static void letakkanBolaPutih(
    std::vector<PoolBall>& balls
) {
    if (balls.empty()) return;

    float r = balls[0].getRadius();

    float hx = TABLE_X + 0.25f * TABLE_WIDTH;
    float hy = TABLE_Y + TABLE_HEIGHT / 2.0f;

    float step = 2.0f * r + 2.0f;

    const int offsets[7] = {0, 1, -1, 2, -2, 3, -3};

    Vector2f chosen(hx, hy);
    bool found = false;

    for (int ix = 0; ix < 6 && !found; ++ix) {
        for (int iy = 0; iy < 7 && !found; ++iy) {

            float x = hx - ix * step;
            float y = hy + offsets[iy] * step;

            if (x < TABLE_X + r + 2.0f)
                continue;

            bool freeSpot = true;

            for (size_t i = 1; i < balls.size(); ++i) {

                if (!balls[i].isActive())
                    continue;

                Vector2f d =
                    balls[i].getOrigin() - Vector2f(x, y);

                if (d.x*d.x + d.y*d.y <
                    (2.0f*r + 1.0f)*(2.0f*r + 1.0f)) {

                    freeSpot = false;
                    break;
                }
            }

            if (freeSpot) {
                chosen = Vector2f(x, y);
                found = true;
            }
        }
    }

    balls[0].setActive(true);
    balls[0].setSpeed(Vector2f(0.0f, 0.0f));
    balls[0].setOrigin(chosen);
}

GameRules::GameRules() {
    reset();
}

void GameRules::reset() {
    phase = PHASE_PLAY;
    lastFoul = false;
    won = false;
    message = "";
}

void GameRules::clearMessage() {
    message = "";
    lastFoul = false;
}

void GameRules::evaluateShot(
    const ShotReport& rep,
    std::vector<PoolBall>& balls
) {
    if (phase == PHASE_OVER || balls.empty())
        return;

    lastFoul = false;

    bool eightPocketed = false;
    int targetPocketed = 0;

    
    for (size_t i = 0; i < rep.pocketed.size(); ++i) {

        if (rep.pocketed[i] == 8) {
            eightPocketed = true;
        }
        else {
            targetPocketed++;
        }
    }

 
    int targetRemaining = 0;

    for (size_t i = 1; i < balls.size(); ++i) {

        if (!balls[i].isActive())
            continue;

        if (balls[i].getNumber() != 8)
            targetRemaining++;
    }

    
    if (eightPocketed && rep.cuePocketed) {
        phase = PHASE_OVER;
        won = false;
        message = "KALAH! Bola putih dan bola 8 masuk bersamaan.";
        return;
    }

   
    if (eightPocketed) {

        
        int targetSebelumTembakan = targetRemaining + targetPocketed;

        bool semuaTargetHabis = (targetSebelumTembakan == 0);
        bool sengaja = (rep.firstHit == 8);

        phase = PHASE_OVER;

        if (semuaTargetHabis) {
            won = true;
            message = "MENANG! Semua bola habis, bola 8 berhasil dimasukkan.";
        }
        else if (sengaja) {
            won = false;
            message = "KALAH! Bola 8 sengaja dibidik sebelum target habis.";
        }
        else {
            won = true;
            message = "MENANG! Bola 8 masuk tidak sengaja.";
        }

        return;
    }

    
    if (rep.cuePocketed) {
        lastFoul = true;

        letakkanBolaPutih(balls);

        message =
            "FOUL! Bola putih masuk lubang. Bola putih dikembalikan.";

        return;
    }

  
    if (rep.firstHit < 0) {
        lastFoul = true;

        message =
            "FOUL! Bola putih tidak mengenai bola target.";

        return;
    }


    if (targetRemaining == 0) {
        message = "Semua target habis! Sekarang bidik bola 8 langsung.";
    }
    else if (targetPocketed > 0) {
        message =
            "Bagus! Sisa " +
            std::to_string(targetRemaining) +
            " bola target.";
    }
    else {
        message = "Belum ada bola masuk. Coba bidik kembali.";
    }
}

int GameRules::remaining(
    int,
    const std::vector<PoolBall>& balls
) const {

    int count = 0;

    for (size_t i = 1; i < balls.size(); ++i) {

        if (balls[i].isActive() &&
            balls[i].getNumber() != 8) {

            count++;
        }
    }

    return count;
}

std::string GameRules::groupName(int) {
    return "SOLO 8-BALL";
}
