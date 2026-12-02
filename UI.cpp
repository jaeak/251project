#include "UI.hpp"
#include "Game.hpp"     // for MAX_DRAWS in the rules summary

#include <cctype>       // for std::tolower
#include <cstdlib>      // for std::exit
#include <iomanip>      // for std::setw
#include <iostream>
#include <stdexcept>    // for the exceptions std::stoi throws

// ANSI codes (see the course ANSI supplement). Every card still prints its suit name,
// so the game is fully playable on a terminal that shows no colour.
const char* const RED = "\033[31m";
const char* const BOLD = "\033[1m";
const char* const RESET = "\033[0m";

// lower-case copy of text so input like "YES" or "Hearts" matches
static std::string toLower(const std::string& text) {
    std::string lower;
    for (char c : text) {
        lower += static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return lower;
}

// hearts and diamonds print in red, like a real deck
static void printCard(const Card& card) {
    bool red = card.getSuit() == HEARTS || card.getSuit() == DIAMONDS;
    std::cout << (red ? RED : "") << card << (red ? RESET : "");
}

UI::UI() {}

UI::~UI() {}

// ---------- private input helpers ----------

std::string UI::readLine() const {
    std::string line;
    if (!std::getline(std::cin, line)) {
        // input was closed (Ctrl+D / Ctrl+Z or end of a piped file), so asking again would loop forever
        std::cout << "\nNo more input, exiting.\n";
        std::exit(0);
    }

    // trim spaces, tabs and the '\r' left by Windows line endings
    const char* spaces = " \t\r\n";
    std::string::size_type start = line.find_first_not_of(spaces);
    if (start == std::string::npos) {
        return "";
    }
    std::string::size_type end = line.find_last_not_of(spaces);
    return line.substr(start, end - start + 1);
}

bool UI::parseInt(const std::string& text, int& result) const {
    try {
        std::size_t used = 0;
        int value = std::stoi(text, &used);
        if (used != text.size()) {
            return false;               // extra characters after the number, ex. "3x"
        }
        result = value;
        return true;
    } catch (const std::exception&) {
        return false;                   // not a number ("abc", "") or too big for an int
    }
}

int UI::readIntInRange(const std::string& prompt, int low, int high) const {
    while (true) {
        std::cout << prompt;
        int value = 0;
        if (parseInt(readLine(), value) && value >= low && value <= high) {
            return value;
        }
        showError("Please enter a number from " + std::to_string(low) + " to " + std::to_string(high) + ".");
    }
}

bool UI::parseSuit(const std::string& text, int& suit) const {
    std::string input = toLower(text);
    for (int s = HEARTS; s <= SPADES; s++) {
        std::string name = toLower(suitToString(s));
        if (input == name || input == name.substr(0, 1)) {
            suit = s;
            return true;
        }
    }
    return false;
}

// ---------- menus ----------

void UI::showWelcome() const {
    std::cout << BOLD
              << "==============================================\n"
              << "                 CRAZY EIGHTS\n"
              << "==============================================\n"
              << RESET
              << "Rules:\n"
              << " - " << MIN_PLAYERS << " to " << MAX_PLAYERS << " players take turns on this computer.\n"
              << " - 2 players get 7 cards each, 3 or more players get 5 each.\n"
              << " - On your turn, play one card that matches the SUIT\n"
              << "   or the RANK of the top card.\n"
              << " - 8s are wild: play one any time, then choose the next suit.\n"
              << " - If you can't play, you draw until you can (up to "
              << MAX_DRAWS << " cards),\n"
              << "   otherwise your turn passes.\n"
              << " - The first player to get rid of all their cards wins!\n\n";
}

int UI::askNumberOfPlayers(int minPlayers, int maxPlayers) const {
    return readIntInRange("How many players (" + std::to_string(minPlayers) + "-" + std::to_string(maxPlayers) + ")? ",
                          minPlayers, maxPlayers);
}

std::string UI::askPlayerName(int playerNumber) const {
    while (true) {
        std::cout << "Name of player " << playerNumber << ": ";
        std::string name = readLine();
        if (!name.empty()) {
            return name;
        }
        showError("Name can't be empty.");
    }
}

bool UI::askPlayAgain() const {
    while (true) {
        std::cout << "\nPlay again? (y/n): ";
        std::string answer = toLower(readLine());
        if (answer == "y" || answer == "yes") {
            return true;
        }
        if (answer == "n" || answer == "no") {
            return false;
        }
        showError("Please type y or n.");
    }
}

// ---------- hot-seat privacy ----------

void UI::clearScreen() const {
    // 2J clears the screen, 3J clears the scrollback so the last hand can't be scrolled back to,
    // H moves the cursor to the top left
    std::cout << "\033[2J\033[3J\033[H" << std::flush;
}

void UI::showHandoff(const std::string& playerName) const {
    clearScreen();
    std::cout << "Pass the computer to " << BOLD << playerName << RESET << ".\n"
              << "Press Enter when ready...";
    readLine();
}

void UI::waitForEnter() const {
    std::cout << "\nPress Enter to end your turn...";
    readLine();
}

// ---------- game display ----------

void UI::showTurnScreen(const std::vector<Player>& players, int currentPlayer,
                        const Card& topCard, int currentSuit) const {
    std::cout << "\n" << BOLD << "========== " << players[currentPlayer].getName()
              << "'s turn ==========" << RESET << "\n";
    showTopCard(topCard, currentSuit);
    showOpponentCounts(players, currentPlayer);
    std::cout << "\nYour hand:\n";
    showHand(players[currentPlayer].getHand());
}

void UI::showHand(const Hand& hand) const {
    const std::vector<Card>& cards = hand.getCards();
    for (std::size_t i = 0; i < cards.size(); i++) {
        std::cout << "  " << std::setw(2) << i + 1 << ") ";   // setw keeps 1-9 lined up with 10+
        printCard(cards[i]);
        std::cout << "\n";
    }
}

void UI::showTopCard(const Card& topCard, int currentSuit) const {
    std::cout << "Top card: ";
    printCard(topCard);
    // the suit is shown separately because it changes after an 8
    std::cout << "    Current suit: " << BOLD << suitToString(currentSuit) << RESET << "\n";
}

void UI::showOpponentCounts(const std::vector<Player>& players, int currentPlayer) const {
    std::cout << "Opponents:\n";
    for (int i = 0; i < static_cast<int>(players.size()); i++) {
        if (i == currentPlayer) {
            continue;
        }
        int count = players[i].getHand().size();
        std::cout << "  " << players[i].getName() << ": " << count << (count == 1 ? " card" : " cards") << "\n";
    }
}

// ---------- player input ----------

int UI::askCardChoice(int handSize) const {
    return readIntInRange("\nChoose a card to play (1-" + std::to_string(handSize) + "): ", 1, handSize);
}

int UI::askSuit() const {
    std::cout << "You played an 8!\n";
    while (true) {
        std::cout << "Choose the new suit (Hearts, Diamonds, Clubs, Spades): ";
        int suit = HEARTS;
        if (parseSuit(readLine(), suit)) {
            return suit;
        }
        showError("Type a suit name or its first letter (H, D, C or S).");
    }
}

// ---------- messages ----------

void UI::showDrawnCard(const Card& card) const {
    std::cout << "You drew: ";
    printCard(card);
    std::cout << "\n";
}

void UI::showMustDraw() const {
    std::cout << "\nYou have no card you can play, so you must draw.\n";
}

void UI::showTurnPassed(const std::string& playerName) const {
    std::cout << playerName << " still can't play, so the turn passes.\n";
}

void UI::showDeckReshuffled() const {
    std::cout << "The draw pile ran out, so the discard pile was shuffled into a new draw pile.\n";
}

void UI::showError(const std::string& message) const {
    std::cout << RED << "Error: " << message << RESET << "\n";
}

void UI::showWinner(const std::string& winnerName) const {
    clearScreen();
    std::cout << BOLD
              << "==============================================\n"
              << "   " << winnerName << " played their last card and WINS!\n"
              << "==============================================\n"
              << RESET;
}

void UI::showGoodbye() const {
    std::cout << "\nThanks for playing Crazy Eights!\n";
}
