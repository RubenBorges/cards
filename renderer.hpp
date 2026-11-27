#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/System/Vector2.hpp>
#include "cards.hpp"

namespace cards {
namespace render {

sf::Color suitColor(suit s);
char32_t suitSymbol(suit s);

void drawCard(sf::RenderTarget &rt, const cards::Card &c, sf::Vector2f pos,
              const sf::Font &font);
// In renderer.hpp (inside namespace cards::render):
void drawCardBack(sf::RenderTarget &rt, sf::Vector2f pos);
// In renderer.hpp (inside namespace cards::render):
void drawDeckShoe(sf::RenderTarget &rt, sf::Vector2f pos);

sf::Sprite makeCardSprite(const cards::Card &c, const sf::Font &font);

} // namespace render
} // namespace cards