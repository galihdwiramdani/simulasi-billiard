#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "PoolBall.hpp"
#include "SimulationController.hpp"

enum Group {
    GROUP_NONE = -1,
    GROUP_SOLID = 0,
    GROUP_STRIPE = 1
};

enum Phase {
    PHASE_PLAY,
    PHASE_OVER
};

class GameRules {
private:
    Phase phase;
    bool lastFoul;
    bool won;
    std::string message;

public:
    GameRules();

    void reset();
    void clearMessage();

    void evaluateShot(
        const ShotReport& rep,
        std::vector<PoolBall>& balls
    );

    int getCurrent() const { return 0; }
    int getGroup(int) const { return GROUP_NONE; }

    int getWinner() const {
        return isOver() ? (won ? 1 : -1) : 0;
    }

    bool isOver() const {
        return phase == PHASE_OVER;
    }

    bool isBreakShot() const { return false; }
    bool wasFoul() const { return lastFoul; }
    bool isWon() const { return won; }

    const std::string& getMessage() const {
        return message;
    }

    int remaining(
        int player,
        const std::vector<PoolBall>& balls
    ) const;

    static std::string groupName(int group);
};
