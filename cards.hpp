#pragma once
#include <array>
#include <random>
#include <set>
#include <vector>
namespace cards {

enum class suit : unsigned short { spades = 1, hearts = 2, diamonds = 3, clubs = 4, nullsuit = 0};

struct Card {
    cards::suit suit;
    char value;
    char padding[3] {}; 

    // Operator overloads
    friend bool operator==(const Card &a, const Card &b) { return a.suit == b.suit && a.value == b.value; }
    friend bool operator!=(const Card &a, const Card &b) { return !(a == b); }
    friend bool operator<(const Card &a, const Card &b) {return a.value < b.value;}
    friend bool operator>(const Card &a, const Card &b) { return b < a; }
};

class Deck {
    std::array<Card, 52> cards;
    std::size_t cards_remaining;  // Tracks the current size of the available "virtual" deck.
    bool shuffled{false};
public:

    Deck();
    auto activeView();
    Card dealRandomCard(); //Deals a random, unused card from the deck
    Card dealCard(); //Deals previously unused card from deck that has been shuffled. Only shuffles ONCE.
    void addCardBack(const Card& card);
    // Reset function: Instantly restores all 52 cards to play in O(1) time
    void reset();

    bool isEmpty() const;
    void removeCard(const Card& card); //remove card from deck
    // Check if Deck is empty as a free function
    friend bool isDeckEmpty(const Deck& deck) { return deck.cards_remaining == 0; }

    bool hasCard(const Card& card) const;
private:
    void shuffle_deck();

    // Thread-Local Pseudorandom Number Generator (PRNG). It's 2.5KB footprint is outside the class structure entirely
    inline std::mt19937& get_thread_engine();
};
class Dealer{
    Deck deck;
    std::set<Card> cardsInPlay;  // Cards currently held by players
public:
    Dealer();
    Card dealCard(); //deals a single card from the deck
    std::vector<Card> n_dealCards(int count); //deals [count] number of cards from deck
    void trackCardsInPlay(const Card& cardInPlay); //Keep track of cards in players' hands and other dealt cards
    void cardRemovedFromPlay(const Card& card);  // Called when player discards
    void resetDeckExcluding();  // Reset but keep in-play cards out
};


struct Player {
std::vector<Card> hand;
};
    struct WinnerState {
    int index = -1;
    int score = -1;
};
//Card Games:
// 1)Blackjack
class ICardGame{
public:
    virtual int checkWinCondition();
    virtual int calculate_score(const Player& player) const = 0; 
    virtual int Play(int playerCount);
};
class Blackjack:public ICardGame{
    //DOES THE GAME KEEP TRACK OF THE SCORES?
    std::vector<int> playerScores;
public:
    int calculate_score(const Player& player) const override;
    int checkWinCondition() override;
    int Play(int playerCount = 2) override;
};
}//namespace cards