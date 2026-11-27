#include "cards.hpp"
#include "fonts.hpp"
#include "renderer.hpp"
#include "valuemap.hpp"
#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>

struct Button {
    sf::RectangleShape box;
    sf::Text label;

    Button(const sf::Font& font, const std::string& text, sf::Vector2f pos, sf::Vector2f size)
        : label(font, text, 20) {
        box.setPosition(pos);
        box.setSize(size);
        box.setFillColor(sf::Color(35, 35, 35));
        box.setOutlineColor(sf::Color::White);
        box.setOutlineThickness(2.f);

        sf::FloatRect bounds = label.getLocalBounds();
        label.setOrigin({bounds.position.x + bounds.size.x / 2.f,
                         bounds.position.y + bounds.size.y / 2.f});
        label.setPosition({pos.x + size.x / 2.f, pos.y + size.y / 2.f});
        label.setFillColor(sf::Color::White);
    }

    bool contains(sf::Vector2f point) const {
        return box.getGlobalBounds().contains(point);
    }

    void updateHover(sf::Vector2f mousePos, bool enabled = true) {
        if (!enabled) {
            box.setFillColor(sf::Color(60, 60, 60));
            label.setFillColor(sf::Color(140, 140, 140));
        } else if (contains(mousePos)) {
            box.setFillColor(sf::Color(70, 130, 70));
            label.setFillColor(sf::Color::White);
        } else {
            box.setFillColor(sf::Color(35, 35, 35));
            label.setFillColor(sf::Color::White);
        }
    }

    void draw(sf::RenderTarget& target) const {
        target.draw(box);
        target.draw(label);
    }
};

// Tracks the slide animation state for a single dealt card
struct AnimatedCard {
    cards::Card card;
    sf::Vector2f startPos;
    sf::Vector2f targetPos;
    float elapsed = 0.f;
    float delay = 0.f;
    float duration = 0.35f; // Slide time in seconds

    sf::Vector2f currentPos() const {
        if (elapsed <= delay) return startPos;
        float t = std::clamp((elapsed - delay) / duration, 0.f, 1.f);
        // Smooth cubic ease-out: fast launch, gentle settle
        float eased = 1.f - std::pow(1.f - t, 3.f);
        return startPos + (targetPos - startPos) * eased;
    }

    bool isDone() const {
        return elapsed >= (delay + duration);
    }
};

int main() {
    using namespace cards::render;

    auto fontPath = cards::fonts::getValidFont();
    if (!fontPath) {
        std::cerr << "Failed to load a valid card font.\n";
        return 1;
    }

    sf::Font font;
    if (!font.openFromFile(*fontPath)) {
        std::cerr << "Could not open font file.\n";
        return 1;
    }

    sf::RenderWindow window(sf::VideoMode(sf::Vector2u{1000, 620}), "SFML Blackjack");
    window.setFramerateLimit(60);

    const sf::Vector2f deckShoePos{870.f, 40.f};

    cards::Blackjack game;
    std::vector<std::vector<AnimatedCard>> visualHands;

    // Syncs visualCards with game state and queues slide animations for any newly dealt cards
    auto syncVisualHands = [&](bool resetAll = false) {
        const auto& players = game.getPlayers();
        if (resetAll || visualHands.size() != players.size()) {
            visualHands.assign(players.size(), {});
        }

        int newCardCount = 0;
        for (std::size_t p = 0; p < players.size(); ++p) {
            float rowY = 40.f + static_cast<float>(p) * 215.f;
            const auto& hand = players[p].hand;

            // Add any cards that aren't in visualHands yet
            for (std::size_t c = visualHands[p].size(); c < hand.size(); ++c) {
                sf::Vector2f target{30.f + static_cast<float>(c) * 95.f, rowY + 40.f};
                visualHands[p].push_back(AnimatedCard{
                    .card = hand[c],
                    .startPos = deckShoePos,
                    .targetPos = target,
                    .elapsed = 0.f,
                    .delay = newCardCount * 0.12f, // Stagger multiple cards by 120ms
                    .duration = 0.35f
                });
                newCardCount++;
            }
        }
    };

    game.startNewGame(2);
    syncVisualHands(true);

    Button hitBtn(font, "Hit [H]", {30.f, 540.f}, {140.f, 48.f});
    Button standBtn(font, "Stand [S]", {190.f, 540.f}, {140.f, 48.f});
    Button restartBtn(font, "New Round [R]", {350.f, 540.f}, {170.f, 48.f});

    sf::Clock clock;

    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();
        sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            } else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Escape) {
                    window.close();
                } else if (key->code == sf::Keyboard::Key::H && !game.isGameOver()) {
                    game.hit();
                    syncVisualHands(false);
                } else if (key->code == sf::Keyboard::Key::S && !game.isGameOver()) {
                    game.stand();
                    syncVisualHands(false);
                } else if (key->code == sf::Keyboard::Key::R) {
                    game.startNewGame(2);
                    syncVisualHands(true);
                }
            } else if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mouse->button == sf::Mouse::Button::Left) {
                    sf::Vector2f clickPos = window.mapPixelToCoords(mouse->position);
                    if (!game.isGameOver() && hitBtn.contains(clickPos)) {
                        game.hit();
                        syncVisualHands(false);
                    } else if (!game.isGameOver() && standBtn.contains(clickPos)) {
                        game.stand();
                        syncVisualHands(false);
                    } else if (restartBtn.contains(clickPos)) {
                        game.startNewGame(2);
                        syncVisualHands(true);
                    }
                }
            }
        }

        // Advance all active card animations
        bool anyAnimating = false;
        for (auto& hand : visualHands) {
            for (auto& animCard : hand) {
                if (!animCard.isDone()) {
                    animCard.elapsed += dt;
                    anyAnimating = true;
                }
            }
        }

        hitBtn.updateHover(mousePos, !game.isGameOver());
        standBtn.updateHover(mousePos, !game.isGameOver());
        restartBtn.updateHover(mousePos, true);

        window.clear(sf::Color(0, 100, 0));

        // Draw deck shoe in top-right
        drawDeckShoe(window, deckShoePos);

        const auto& players = game.getPlayers();
        const auto& scores = game.getScores();

        for (std::size_t p = 0; p < players.size(); ++p) {
            float rowY = 40.f + static_cast<float>(p) * 215.f;
            bool isDealer = (p == 0);
            bool hideHoleCard = (isDealer && !game.isGameOver());

            std::string name = isDealer ? "Dealer" : "Player";
            std::string scoreStr;

            if (hideHoleCard && !players[p].hand.empty()) {
                int visibleVal = deck_value_map[static_cast<unsigned char>(players[p].hand[0].value)];
                scoreStr = std::to_string(visibleVal) + " + ?";
            } else {
                scoreStr = std::to_string(scores[p]);
                if (scores[p] > 21) scoreStr += " (BUST!)";
            }

            sf::Text header(font, name + " | Score: " + scoreStr, 24);
            header.setFillColor((!hideHoleCard && scores[p] > 21) ? sf::Color(255, 120, 120) : sf::Color::Yellow);
            header.setPosition({30.f, rowY});
            window.draw(header);

            // Draw stationary cards first, then sliding cards on top
            for (std::size_t c = 0; c < visualHands[p].size(); ++c) {
                const auto& animCard = visualHands[p][c];
                if (animCard.elapsed < animCard.delay) continue; // Still waiting in the deck

                sf::Vector2f pos = animCard.currentPos();
                if (hideHoleCard && c == 1) {
                    drawCardBack(window, pos);
                } else {
                    drawCard(window, animCard.card, pos, font);
                }
            }
        }

        // Show Result Banner once animations finish
        if (game.isGameOver() && !anyAnimating) {
            int winner = game.getWinner();
            std::string result;
            if (scores[0] <= 21 && scores[1] <= 21 && scores[0] == scores[1]) {
                result = "Push (Tie) at " + std::to_string(scores[1]) + "!";
            } else if (winner == 1) {
                result = "You Win! (" + std::to_string(scores[1]) + " vs " + std::to_string(scores[0]) + ")";
            } else if (winner == 0) {
                result = "Dealer Wins! (" + std::to_string(scores[0]) + ")";
            } else {
                result = "Everyone Busted!";
            }

            sf::Text banner(font, result, 26);
            banner.setFillColor(sf::Color::Cyan);
            banner.setPosition({30.f, 480.f});
            window.draw(banner);
        }

        hitBtn.draw(window);
        standBtn.draw(window);
        restartBtn.draw(window);

        window.display();
    }

    return 0;
}
