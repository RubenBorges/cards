#include "renderer.hpp"
#include <string>
namespace cards {
namespace render {

sf::Color suitColor(suit s) {
  return (s == suit::hearts || s == suit::diamonds) ? sf::Color(200, 0, 0)
                                                    : sf::Color::Black;
}

char32_t suitSymbol(suit s) {
  switch (s) {
  case suit::spades:
    return U'♠';
  case suit::hearts:
    return U'♥';
  case suit::diamonds:
    return U'♦';
  case suit::clubs:
    return U'♣';
  case suit::nullsuit:
    return U'_';
  }
  return U'?';
}

static std::string rankStringFromValue(char v) {
  if (v == 'T')
    return "10";
  return std::string(1, v);
}

void drawCard(sf::RenderTarget &rt, const cards::Card &c, sf::Vector2f pos,
              const sf::Font &font) {
  constexpr float W = 80.f;
  constexpr float H = 120.f;

  // Card background
  sf::RectangleShape rect({W, H});
  rect.setPosition(pos);
  rect.setFillColor(sf::Color::White);
  rect.setOutlineColor(sf::Color::Black);
  rect.setOutlineThickness(2.f);
  rt.draw(rect);

  // Rank text
  std::string rankStr = rankStringFromValue(c.value);
  sf::Text rankText(font, rankStr, 24);
  rankText.setFillColor(suitColor(c.suit));
  rankText.setPosition(sf::Vector2f{pos.x + 8.f, pos.y + 4.f});
  rt.draw(rankText);

  // suit symbol
  sf::Text suitText(font, sf::String(suitSymbol(c.suit)), 28);
  suitText.setFillColor(suitColor(c.suit));
  suitText.setPosition(sf::Vector2f{pos.x + 8.f, pos.y + 28.f});
  rt.draw(suitText);

  // Large center suit
  sf::Text center(font, sf::String(suitSymbol(c.suit)), 48);
  center.setFillColor(suitColor(c.suit));
  center.setPosition(
      sf::Vector2f{pos.x + W / 2.f - 16.f, pos.y + H / 2.f - 24.f});
  rt.draw(center);
}
// In renderer.cpp (inside namespace cards::render):
void drawCardBack(sf::RenderTarget &rt, sf::Vector2f pos) {
  constexpr float W = 80.f;
  constexpr float H = 120.f;

  // White card border
  sf::RectangleShape outer({W, H});
  outer.setPosition(pos);
  outer.setFillColor(sf::Color::White);
  outer.setOutlineColor(sf::Color::Black);
  outer.setOutlineThickness(2.f);
  rt.draw(outer);

  // Classic red patterned back
  sf::RectangleShape inner({W - 12.f, H - 12.f});
  inner.setPosition({pos.x + 6.f, pos.y + 6.f});
  inner.setFillColor(sf::Color(175, 25, 25));
  rt.draw(inner);
}
// In renderer.cpp (inside namespace cards::render):
void drawDeckShoe(sf::RenderTarget &rt, sf::Vector2f pos) {
  // Draw 4 stacked card backs slightly offset to create a 3D deck pile
  for (int i = 0; i < 4; ++i) {
    drawCardBack(rt, {pos.x - i * 3.f, pos.y + i * 3.f});
  }
}

sf::Sprite makeCardSprite(const cards::Card &c, const sf::Font &font) {
  constexpr unsigned int W = 80;
  constexpr unsigned int H = 120;

  sf::RenderTexture rt(sf::Vector2u{W, H});
  rt.clear(sf::Color::Transparent);

  // Draw card background
  sf::RectangleShape rect({static_cast<float>(W), static_cast<float>(H)});
  rect.setFillColor(sf::Color::White);
  rect.setOutlineColor(sf::Color::Black);
  rect.setOutlineThickness(2.f);
  rt.draw(rect);

  // Rank
  std::string rankStr = rankStringFromValue(c.value);
  sf::Text rankText(font, rankStr, 24);
  rankText.setFillColor(suitColor(c.suit));
  rankText.setPosition(sf::Vector2f{8.f, 4.f});
  rt.draw(rankText);

  // suit
  sf::Text suitText(font, sf::String(suitSymbol(c.suit)), 28);
  suitText.setFillColor(suitColor(c.suit));
  suitText.setPosition(sf::Vector2f{8.f, 28.f});
  rt.draw(suitText);

  // Center suit
  sf::Text center(font, sf::String(suitSymbol(c.suit)), 48);
  center.setFillColor(suitColor(c.suit));
  center.setPosition(sf::Vector2f{W / 2.f - 16.f, H / 2.f - 24.f});
  rt.draw(center);

  rt.display();

  sf::Sprite sprite(rt.getTexture());
  sprite.setOrigin(sf::Vector2f{W / 2.f, H / 2.f}); // rotation around center
  return sprite;
}

} // namespace render
} // namespace cards