#include "Hand.hpp"

//creates an empty hand
Hand::Hand() {}

void Hand::addCard(const Card& card) //adds card to the cards (players cards)
{
    cards.push_back(card);
}

Card Hand::removeCard(int index) 
{
    Card removedCard = cards[index]; //removedCard becomes the card chosen at the index given (we copy this to Card object since we need it later to place in the discard Pile)
    cards.erase(cards.begin() + index); //deletes the card from cards vector
    return removedCard;
}

Card Hand::getCard(int index) const //returns copy of specific card at index in cards vector
{
    return cards[index];
}

const std::vector<Card>& Hand::getCards() const //returns access to the entire cards vector
{
    return cards;
}

int Hand::size() const //displays number of cards in hand (cards)
{
    return cards.size();
}

bool Hand::isEmpty() const //returns true if hand is empty
{
    return cards.empty();
}

//finds indices (plural of index) of all cards that the player is allowed to play based on the rules of the game
std::vector<int> Hand::getPlayableIndices(const Card& topCard, int currentSuit) const 
{
    std::vector<int> playableIndices; //creates empty vector called playableIndices
    for (int i = 0; i < size(); i++)
    {
        if (cards[i].canPlayOn(topCard, currentSuit)) //canPlayOn is found in the Card.hpp
        {
            playableIndices.push_back(i); //adds card that can be placed on top to the playerIndices vector
        }
    }
    return playableIndices;
}

//if any card is playable, returns true
bool Hand::hasPlayable(const Card& topCard, int currentSuit) const 
{

    for (int i = 0; i < size(); i++) {
        if (cards[i].canPlayOn(topCard, currentSuit)) {
            return true;
        }
    }

    return false;
}

//returns true if you can play a a specific card at given index to the discardPile
bool Hand::canPlayIndex(int index, const Card& topCard, int currentSuit) const
{
    if (index < 0 || index >= size()) //if index is invalid, returns false
    {
        return false;
    }
    return cards[index].canPlayOn(topCard, currentSuit); //otherwise returns if it's playable
}

void Hand::clear() //clear cards in hand
{
    cards.clear();
}
