#include "Card.hpp"

Card::Card() : rank(0), suit(HEARTS) {} // placeholder card for vectors

Card::Card(int rank, int suit) : rank(rank), suit(suit) {}

int Card::getRank() const {
    return rank;
}

int Card::getSuit() const {
    return suit;
}

std::string Card::getRankName() const {
    // only Ace and face cards need word names, 2 to 10 use their numbers
    switch(rank) {
        case 1: return "Ace";
        case 11: return "Jack";
        case 12: return "Queen";
        case 13: return "King";
        default:
            if (rank >= 2 && rank <= 10) {
                return std::to_string(rank);
            }
            return "Unknown";
    }
}

std::string Card::getSuitName() const {
    return suitToString(suit);
}

void Card::print(std::ostream& out) const{
    out << getRankName() << " of " << getSuitName();
}

bool Card::isValid() const {
    return rank >= MIN_RANK && rank <= MAX_RANK
        && suit >= HEARTS && suit <= SPADES;
}

bool Card::isEight() const {     
    return rank == WILD_RANK;
}

// 8s are wild and can be played on anything
bool Card::canPlayOn(const Card& topCard, int currentSuit) const {
    if (!isValid()) {
        return false;
    }

    if (isEight()) {
        return true;
    }

    // compare current suit instead of the top card's suit since 8 may have changed active suit
    if (suit == currentSuit){
        return true;
    }

    return rank == topCard.getRank();
}

bool Card::operator==(const Card& other) const {
    return rank == other.rank && suit == other.suit;
}

// returns out so outputs can be chained
std::ostream& operator <<(std::ostream& out, const Card& card) {
    card.print(out);
    return out;
}

std::string suitToString(int suit){
    switch(suit) {
        case HEARTS: return "Hearts";
        case DIAMONDS: return "Diamonds";
        case CLUBS: return "Clubs";
        case SPADES: return "Spades";
        default: return "Unknown";
    }
}
