#include "Player.hpp"

// Save the name, hand starts empty
Player::Player(std::string name) : name(name) {
}

// Return the name for printing
std::string Player::getName() const {
    return name;
}

// Real hand, so Game can add/remove cards
Hand& Player::getHand() {
    return hand;
}

// Same hand, read-only
const Hand& Player::getHand() const {
    return hand;
}
