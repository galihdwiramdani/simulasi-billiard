#pragma once
#include <SFML/Graphics.hpp>
#include <string>

namespace Ui {

enum Align { ALIGN_LEFT, ALIGN_CENTER, ALIGN_RIGHT };

bool  loadFont();

void  drawText(sf::RenderWindow& window, const std::string& teks,
               float x, float y, unsigned int ukuran,
               const sf::Color& warna, Align rata = ALIGN_LEFT);

float textWidth(const std::string& teks, unsigned int ukuran);

void  drawGradient(sf::RenderWindow& window, float x, float y, float w, float h,
                   const sf::Color& atas, const sf::Color& bawah);

void  drawRounded(sf::RenderWindow& window, float x, float y, float w, float h,
                  float r, const sf::Color& isi,
                  float garis = 0.0f,
                  const sf::Color& warnaGaris = sf::Color(0, 0, 0, 0));

void  drawLine(sf::RenderWindow& window, sf::Vector2f a, sf::Vector2f b,
               float tebal, const sf::Color& warna);

void  drawCue(sf::RenderWindow& window, sf::Vector2f ujung, sf::Vector2f arahBelakang,
              float panjang, float lebarUjung, float lebarPangkal, bool bayangan);

void  drawCheckbox(sf::RenderWindow& window, float x, float y, bool aktif, bool hover);
void  drawSwitch(sf::RenderWindow& window, float x, float y, float w, float h, bool aktif);

bool  contains(sf::Vector2f p, float x, float y, float w, float h);

std::string toText(int nilai);
std::string timeText(float detik);

class Button {

public:
    enum Style { STYLE_GREEN, STYLE_ORANGE, STYLE_BLUE, STYLE_DARK };

private:
    float       x, y, w, h;
    std::string label;
    Style       style;
    unsigned    ukuran;
    bool        ikonPutar;

public:
    Button();
    Button(float px, float py, float pw, float ph, const std::string& teks,
           Style s, unsigned int fontSize, bool play = false);

    bool contains(sf::Vector2f p) const;
    void render(sf::RenderWindow& window, sf::Vector2f mouse) const;
};

}
