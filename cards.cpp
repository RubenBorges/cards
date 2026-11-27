#include "valuemap.hpp"
#include "cards.hpp"
#include <algorithm>
#include <array>
#include <random>
#include <ranges>
#include <vector>
#include <iostream>

namespace cards {


/// Deck Class Definitions
Deck::Deck() : cards_remaining(52) {
  std::size_t i = 0;
  for (suit s : {suit::clubs, suit::diamonds, suit::hearts, suit::spades}) {
    for (char value :
         {'2', '3', '4', '5', '6', '7', '8', '9', 'T', 'J', 'Q', 'K', 'A'}) {
      cards[i++] = Card{s, value};
    }
  }
}

auto Deck::activeView() { return cards | std::views::take(cards_remaining); }

Card Deck::dealRandomCard() {
  if (isEmpty())
    return Card{
        suit::nullsuit,
        '0'}; // Return a default card if trying to deal from an empty deck

  std::uniform_int_distribution<std::size_t> distr(0, cards_remaining - 1);
  std::size_t pulled = distr(get_thread_engine());
  Card card = cards[pulled]; // Selected Card

  std::swap(cards[pulled], cards[cards_remaining - 1]); // Swap the pulled card with the LAST ACTIVE card in the array
  cards_remaining--; // Virtually shrink the deck size by 1, effectively
                     // ignoring the swapped card

  return card;
}

// Deal a card from deck that has been shuffled.
Card Deck::dealCard() {
  if (isEmpty())
    return Card{suit::nullsuit, '0'};
  if (!shuffled)
    shuffle_deck();
  return cards[--cards_remaining];
}

// Reset function: Instantly restores all 52 cards to play in O(1) time
void Deck::reset() { 
  cards_remaining = 52;
}

bool Deck::isEmpty() const { return cards_remaining == 0; }

bool Deck::hasCard(const Card &card) const {
  // Create a lightweight view of only the remaining cards
  auto active_view = cards | std::views::take(cards_remaining);

  // Search exclusively within this active view
  return std::ranges::any_of(active_view, [&](const Card &c) {
    return c.suit == card.suit && c.value == card.value;
  });
}

void Deck::addCardBack(const Card &card) {
  if (cards_remaining >= 52) {
    return;
  } // Don't add if deck is already full

  // Find the card's position in the entire array
  std::size_t pos = 0;
  bool found = false;
  for (std::size_t i = 0; i < 52; ++i) {
    if (cards[i].suit == card.suit && cards[i].value == card.value) {
      pos = i;
      found = true;
      break;
    }
  }
  if (!found) {
    return;
  } // Card not found in deck
  if (pos < cards_remaining) {
    return;
  } // If card is already in active view, do nothing

  // Swap the inactive card with the first inactive position (at
  // cards_remaining)
  std::swap(cards[pos], cards[cards_remaining]);
  cards_remaining++; // Expand active view to include this card
};

void Deck::shuffle_deck() {
  cards_remaining = 52; // Bring all 52 cards back into play
  std::shuffle(cards.begin(), cards.end(), get_thread_engine()); // Shuffle the entire array
  shuffled = true;                 // Mark the deck state
}
void Deck::removeCard(const Card &card) {
  // Don't remove if deck is already empty
  if (cards_remaining == 0) {
    return;
  }

  // Find the card's position in the entire array
  std::size_t pos = 0;
  bool found = false;
  for (std::size_t i = 0; i < 52; ++i) {
    if (cards[i].suit == card.suit && cards[i].value == card.value) {
      pos = i;
      found = true;
      break;
    }
  }
  if (!found) {
    return;
  } // Card not found in deck
  if (pos >= cards_remaining) {
    return;
  } // If card is already outside active view, do nothing

  std::swap(cards[pos], cards[cards_remaining - 1]); // Swap the active card with the last active
                                                      // card, then shrink active view
  cards_remaining--;               // Shrink active view to exclude this card
}
// Thread-Local Pseudorandom Number Generator (PRNG). It's 2.5KB footprint is
// outside the class structure entirely
inline std::mt19937 &Deck::get_thread_engine() {
  static thread_local std::mt19937 gen(std::random_device{}());
  return gen;
};

// Dealer Class Definitions
Dealer::Dealer():deck(){}; // empty constructor


// In cards.cpp:
void Dealer::resetAndShuffle() {
    cardsInPlay.clear();
    deck.shuffle_deck(); // Resets cards_remaining = 52 and randomizes the array
}

  Card Dealer::dealCard() {
  Card card{deck.dealCard()};
  if (card.suit == suit::nullsuit) {
    if (cardsInPlay.size() >= 52) {
      resetAndShuffle(); // Safety fallback if all 52 cards are tracked
    } else {
      resetDeckExcluding();
      deck.shuffle_deck();
      for (const auto &c : cardsInPlay) {
        deck.removeCard(c);
      }
    }
    card = deck.dealCard();
  }
  if (card.suit != suit::nullsuit) {
    trackCardsInPlay(card);
  }
  return card;
}

std::vector<Card> Dealer::n_dealCards(int count) {
  std::vector<Card> dealt;
  dealt.reserve(count);
  for (int i = 0; i < count; ++i) {
    dealt.push_back(dealCard()); // Reuse dealCard() so empty-deck logic lives in one place
  }
  return dealt;
}
// In cards.cpp:
void Dealer::clearCardsInPlay() {
    cardsInPlay.clear();
    deck.reset();
}

void Dealer::trackCardsInPlay(const Card &card) { cardsInPlay.insert(card); };
void Dealer::cardRemovedFromPlay(const Card &card) {
  cardsInPlay.erase(card);
}; // Keep track of cards removed from active hands
void Dealer::resetDeckExcluding() {
  deck.reset();
  for (const auto &card : cardsInPlay) {
    deck.removeCard(card);
  } // Mark as unavailable
}

// 1. Score Calculation with Dynamic Ace Handling (11 or 1)
int Blackjack::calculate_score(const Player &player) const {
    int score = 0;
    int aceCount = 0;

    for (const auto& c : player.hand) {
        if (c.suit == suit::nullsuit) continue; // Ignore empty-deck sentinel cards

        if (c.value == 'A') {
            aceCount++;
            score += 11;
        } else if (auto it = deck_value_map.find(c.value); it != deck_value_map.end()) {
            score += it->second;
        }
    }

    while (score > 21 && aceCount > 0) {
        score -= 10;
        aceCount--;
    }

    return score;
}

// 2. Evaluate Winner (Returns winning player index, or -1 if everyone busted)
int Blackjack::checkWinCondition() {
    int bestIndex = -1;
    int bestScore = -1;

    for (std::size_t i = 0; i < playerScores.size(); ++i) {
        int s = playerScores[i];
        if (s <= 21 && s > bestScore) {
            bestScore = s;
            bestIndex = static_cast<int>(i);
        }
    }
    return bestIndex; // Returns -1 if all players busted (> 21)
}

void Blackjack::printHand(int playerIndex) const {
    std::cout << "Player " << playerIndex << " hand: ";
    for (const auto& c : players[playerIndex].hand) {
        std::cout << c.value << " ";
    }
    std::cout << "(Score: " << playerScores[playerIndex] << ")\n";
}

// 3. Multi-Round Game Loop
int Blackjack::Play(int playerCount) {
    // Reset game state for a fresh game
    players.assign(playerCount, Player{});
    playerScores.assign(playerCount, 0);
    stood.assign(playerCount, false);

    // Initial Deal: 2 cards per player
    for (int i = 0; i < playerCount; ++i) {
        players[i].hand = dealer.n_dealCards(2);
        playerScores[i] = calculate_score(players[i]);
        if (playerScores[i] == 21) {
            stood[i] = true; // Natural Blackjack automatically stands
        }
    }

    // Turn-by-turn rounds until every player either stands or busts
    while (std::ranges::any_of(stood, [](bool s) { return !s; })) {
        for (int i = 0; i < playerCount; ++i) {
            if (stood[i]) continue;

            printHand(i);
            std::cout << "Player " << i << " - (h)it or (s)tand? ";
            char choice;
            std::cin >> choice;

            if (choice == 'h' || choice == 'H') {
                players[i].hand.push_back(dealer.dealCard());
                playerScores[i] = calculate_score(players[i]);
                printHand(i);

                if (playerScores[i] > 21) {
                    std::cout << "Player " << i << " BUSTS!\n";
                    stood[i] = true;
                } else if (playerScores[i] == 21) {
                    stood[i] = true;
                }
            } else {
                stood[i] = true;
            }
        }
    }

    // All turns complete -> determine highest valid hand
    int winner = checkWinCondition();
    if (winner != -1) {
        std::cout << "\nWinner is Player " << winner << " with " << playerScores[winner] << "!\n";
    } else {
        std::cout << "\nEveryone busted! No winner.\n";
    }

    return winner;
}
// Add to cards.cpp:

void Blackjack::hit() {
    if (gameOver) return;
    players[currentPlayer].hand.push_back(dealer.dealCard());
    playerScores[currentPlayer] = calculate_score(players[currentPlayer]);
    if (playerScores[currentPlayer] >= 21) {
        stood[currentPlayer] = true;
        advanceTurn();
    }
}

void Blackjack::stand() {
    if (gameOver) return;
    stood[currentPlayer] = true;
    advanceTurn();
}
// Update advanceTurn() in cards.cpp:
void Blackjack::startNewGame(int playerCount) {
      dealer.resetAndShuffle(); // Always restore all 52 cards and shuffle at the start of every round
    players.assign(playerCount, Player{});
    playerScores.assign(playerCount, 0);
    stood.assign(playerCount, false);
    currentPlayer = 1; // Human player goes first; index 0 is the Dealer
    winnerIndex = -1;
    gameOver = false;

    for (int i = 0; i < playerCount; ++i) {
        players[i].hand = dealer.n_dealCards(2);
        playerScores[i] = calculate_score(players[i]);
    }

    // Check for natural 21 immediately
    if (playerScores[1] == 21 || playerScores[0] == 21) {
        stood[1] = true;
        advanceTurn();
    }
}
void Blackjack::advanceTurn() {
    for (std::size_t i = 1; i < players.size(); ++i) {
        if (!stood[i]) {
            currentPlayer = static_cast<int>(i);
            return;
        }
    }

    currentPlayer = 0;
    bool anyHumanAlive = false;
    for (std::size_t i = 1; i < players.size(); ++i) {
        if (playerScores[i] <= 21) anyHumanAlive = true;
    }

    while (anyHumanAlive && playerScores[0] < 17) {
        players[0].hand.push_back(dealer.dealCard());
        playerScores[0] = calculate_score(players[0]);
    }

    stood[0] = true;
    gameOver = true;
    winnerIndex = checkWinCondition();

    dealer.resetAndShuffle(); // Clears in-play cards and shuffles all 52 cards back into the deck
}


bool Blackjack::isGameOver() const { return gameOver; }

// Minimal definitions for ICardGame virtual methods to ensure a vtable is emitted
int ICardGame::checkWinCondition() { return -2; }
int ICardGame::Play(int playerCount) { return playerCount-1; }

} // namespace cards
