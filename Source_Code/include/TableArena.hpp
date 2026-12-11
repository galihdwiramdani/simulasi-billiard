#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Cushion.hpp"
#include "Pocket.hpp"

class TableArena {

private:
    sf::VertexArray      cloth;
    std::vector<Cushion> cushions;
    std::vector<Pocket>  pockets;

    void buildCloth();
    void drawDiamonds(sf::RenderWindow& window);

public:
    TableArena();

    void buildTable();

    void render(sf::RenderWindow& window);

    const std::vector<Cushion>& getCushions() const;
    const std::vector<Pocket>&  getPockets()  const;
};
