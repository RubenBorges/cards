#include "valuemap.hpp"
#include "cards.hpp"
#include "renderer.hpp"
#include "fonts.hpp"
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/System/Vector2.hpp>
//#include <array>
#include <iostream>
#include <vector>

// int Play_Blackjack(int playerCount){
//     cards::Dealer dealer;
//     cards::Deck deck;
//     cards::Blackjack bjack;
//     bjack.Play(playerCount);

    
//     return 0;
// };

int main() {
  using namespace cards::render;
//cards::Deck deck1;
cards::Dealer dealer;
  sf::RenderWindow window(sf::VideoMode(sf::Vector2u{1000, 600}),
                          "SFML Blackjack");
//std::string fpath;
                    //      std::cin>> fpath;
  sf::Font font{cards::fonts::getValidFont().value()};
//   std::array<std::string_view, 13> ranks = {"A", "2", "3",  "4", "5", "6", "7",
//                                             "8", "9", "10", "J", "Q", "K"};

//   std::array<cards::suit, 4> suits = {cards::suit::spades, cards::suit::hearts,
//                                       cards::suit::diamonds,
//                                       cards::suit::clubs};

  std::vector<cards::Card> deck {dealer.n_dealCards(10)};

  for (auto card : deck)std::cout<<deck_value_map[card.value]<<"\n";

  while (window.isOpen()) {
    while (const std::optional event = window.pollEvent())
      // Window closed or escape key pressed: exit
      if (event->is<sf::Event::Closed>() ||
          (event->is<sf::Event::KeyPressed>() &&
           event->getIf<sf::Event::KeyPressed>()->code ==
               sf::Keyboard::Key::Escape))
        window.close();

    window.clear(sf::Color(0, 100, 0)); // felt

    // Draw first 10 cards as a demo
    float x = 20.f;
    for (int i = 0; i < 10 && i < static_cast<int>(deck.size()); ++i) {
      drawCard(window, deck[i], {x, 50.f}, font);
      x += 100.f;
    }

    window.display();
  }
  return 0;
}
