#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "PoolBall.hpp"
#include "TableArena.hpp"

struct ShotReport {
    std::vector<int> pocketed;     
    bool             cuePocketed;  
    int              firstHit;     

    ShotReport() : cuePocketed(false), firstHit(-1) {}
};

class SimulationController {

private:
    std::vector<PoolBall>& balls;
    TableArena&            arena;
    ShotReport             report;

    void step(float dt);
    void checkPockets();

public:
    SimulationController(std::vector<PoolBall>& b, TableArena& a);

    void shoot(float power, float angle);
    void update(float dt);
    bool isIdle() const;

    const ShotReport& getReport() const;

    void traceAim(sf::Vector2f start, float angle, sf::Vector2f& collision,
                  sf::Vector2f& expectedEnd, bool& targetHit) const;
};
