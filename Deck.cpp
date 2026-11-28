#include "Deck.hpp"

#include <algorithm>    // for std::shuffle
#include <random>    // for std::mt19937 and std::random_device

static std::mt19937& randomEngine() {
    static std::mt19937 engine(std::random_device{}());
    return engine;
}   // uses mt19937 which is C++'s standard random generator which is ideal for std::shuffle
// it is seeded once from random_device so each run shuffles differently and static keeps it created only once

Deck::Deck(){
    build();
}

void Deck::build() {
    cards.clear();  // remove leftover cards from prev. game
    cards.reserve(52);  // set aside space for 52 cards so vector doesnt' keep resizing

    // 52 cards in order unshuffled
    for (int suit = HEARTS; suit <= SPADES; suit++){
        for (int rank = MIN_RANK; rank <= MAX_RANK; rank++) {
            cards.push_back(Card(rank, suit));
        }
    }
}

// randomly reorders every card using the generator 
void Deck::shuffle() {
    std::shuffle(cards.begin(), cards.end(), randomEngine());
}

Card Deck::draw() {
    if (cards.empty()) {
        return Card();
    }

    // top of the deck is the back of the vector since removing from back is fast and deosn't shift every card
    Card top = cards.back();
    cards.pop_back();
    return top;
}

bool Deck::isEmpty() const {
    return cards.empty();
}

// vector size() returns an unsigned type so convert it to int to avoid signed/unsigned warnings
int Deck::size() const {
    return static_cast<int>(cards.size());
}

 // skip placeholder/invalid cards so 52 card total stays correct
void Deck::addCard(const Card& card){
    if (card.isValid()) {
        cards.push_back(card);
    }
}


void Deck::refill(const std::vector<Card>& discardCards) {
    for (const Card& card : discardCards) {
        addCard(card);
    }
    shuffle();  // returned discard cards would otherwise come back in order they were played
}