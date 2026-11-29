#include "DiscardPile.hpp"

//HEARTS is just a placeholder since there are no cards when you first create a discard pile
DiscardPile::DiscardPile() 
{
    currentSuit = HEARTS;
}

//Add card to the discard pile
void DiscardPile::addCard(const Card& card) 
{
    cards.push_back(card); //adds the card to the end of the pile
    currentSuit = card.getSuit(); //currentSuit becomes the card we just added - last in, first out (LIFO)
}

void DiscardPile::setSuit(int suit) 
{ //sets the top card suit to int suit
    currentSuit = suit;
}

Card DiscardPile::getTopCard() const //returns top card (last card added to pile is the top card)
{ 
    return cards.back();
}

int DiscardPile::getCurrentSuit() const //returns currentSuit of the top card
{
    return currentSuit;
}

bool DiscardPile::isEmpty() const //checks if cards (vector, kind of like an array) is empty (returns true if it is)
{
    return cards.empty();
}

int DiscardPile::size() const //returns the # cards in cards vector
{
    return cards.size();
}

//When we run out of cards in the normal deck, we take all the cards except the top card in the discardpile, shuffle them, and add them to the deck
std::vector<Card> DiscardPile::takeAllButTop() 
{ 
    if (cards.size() <= 1) //if discardPile is empty or only contains one card (the top card), it will return an empty vector (essentially you cannot add any cards from the discard pile to the normal deck)
    {
        return {};
    }

    std::vector<Card> removedCards(cards.begin(), cards.end() - 1); //creates a vector "removedCards" that contains all cards except the last one added (the top card)
    cards.erase(cards.begin(), cards.end() - 1); //deletes cards except top card in the vector (since we just "transferred" them over to the deck)
    return removedCards;
}

void DiscardPile::clear() //deletes all cards, sets suit to a placeholder (HEARTS in this case)
{
    cards.clear();
    currentSuit = HEARTS;
}
