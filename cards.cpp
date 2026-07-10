#include "valuemap.hpp"
#include "cards.hpp"
#include <algorithm>
#include <array>
#include <random>
#include <ranges>
#include <vector>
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
void Deck::reset() { cards_remaining = 52; }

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

// TODO: HANDLE EMPTY DECK
Card Dealer::dealCard() {
  Card card{deck.dealCard()};
  if (card.suit == suit::nullsuit) {
    resetDeckExcluding();   // reset deck
    card = deck.dealCard(); // deal new card
  }
  trackCardsInPlay(
      card); // Cards being dealt MUST be tracked in case of deck reset
  return card;
};

    std::vector<Card> Dealer::n_dealCards(int count) {
  std::vector<Card> cards;
  for (int i = 0; i < count; ++i) {
    Card card{deck.dealCard()};
    if (card.suit == suit::nullsuit) {
      resetDeckExcluding();
      card = deck.dealCard();
    }
    cards.push_back(card);
    trackCardsInPlay(
        card); // Cards being dealt MUST be tracked in case of deck reset
  }
  return cards;
};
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

int Blackjack::calculate_score(const Player &player) const {
  int score{0};
  for (auto c : player.hand) {
    score += deck_value_map[c.value];
  }
  return score;
};

int Blackjack::checkWinCondition() {
  if (playerScores.empty()) return -2;

  // Create an index sequence and pick the index with the best valid score
  std::vector<std::size_t> idx(playerScores.size());
  std::iota(idx.begin(), idx.end(), 0);

  auto cmp = [&](std::size_t a, std::size_t b) {
    int sa = playerScores[a];
    int sb = playerScores[b];
    bool a_valid = sa < 22;
    bool b_valid = sb < 22;
    if (a_valid != b_valid) return a_valid < b_valid; // false < true -> a < b
    return sa < sb;
  };

  auto it = std::ranges::max_element(idx, cmp);
  if (it == idx.end()) return -2;
  std::size_t best = *it;
  if (playerScores[best] < 22) return static_cast<int>(best);
  return -2;
}

int Blackjack::Play(int playerCount) {
  // Add Players to a Player Array
  std::vector<Player> players;
  Dealer dealer;
  int winner {-1};
  bool GameEndCondition{false};
  // Initialize Game START state
  for (auto i = 0; i <= playerCount; ++i) {
    players.push_back(Player{});
  } // Initialize Players
  for (auto player : players) {
    player.hand = dealer.n_dealCards(2);
  } // Initialize Playerrs Hands with 2 Cards
  while (GameEndCondition == false) {
    // ROUND BEGIN:
    // Allow Players to check cards and decide action
    // DRAW CARDS OR PRINT CARDS
    // Prompt Action

    // Update Scores
    for (int i{0}; auto player : players) {
      int score = calculate_score(player);
      playerScores[i++] = score;
    }
    // Check Win Condition. 
    if (int condition = checkWinCondition(); condition > -1) {
      winner = condition;
      GameEndCondition = true;
    }
  }
  return winner;
};

// Minimal definitions for ICardGame virtual methods to ensure a vtable is emitted
int ICardGame::checkWinCondition() { return -2; }
int ICardGame::Play(int playerCount) { return playerCount-1; }

} // namespace cards
