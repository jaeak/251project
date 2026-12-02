#include "Game.hpp"
#include <vector>
#include <random>

static std::mt19937 rng(std::random_device{}());   // random numbers

// Start empty, turn 0
Game::Game() : currentPlayer(0) {
}

// Whole game: setup, turns, winner, play again
void Game::run() {
    ui.showWelcome();

    bool playing = true;
    while (playing) {
        setup();
        flipStartingCard();

        while (true) {
            playTurn();
            if (hasWinner()) {            // check before moving on
                ui.showWinner(players[currentPlayer].getName());
                break;
            }
            nextPlayer();
        }

        if (ui.askPlayAgain()) {
            resetGame();
        } else {
            ui.showGoodbye();
            playing = false;
        }
    }
}

// New deck, players, deal, random first player
void Game::setup() {
    deck.build();
    deck.shuffle();

    int numPlayers = ui.askNumberOfPlayers(MIN_PLAYERS, MAX_PLAYERS);
    for (int i = 1; i <= numPlayers; i++) {
        players.push_back(Player(ui.askPlayerName(i)));
    }

    int cardsEach = (numPlayers == 2) ? 7 : 5;     // 7 for 2 players, else 5
    for (int round = 0; round < cardsEach; round++) {
        for (int i = 0; i < numPlayers; i++) {
            players[i].getHand().addCard(deck.draw());
        }
    }

    std::uniform_int_distribution<int> pick(0, numPlayers - 1);
    currentPlayer = pick(rng);
}

// First card on the pile, never an 8
void Game::flipStartingCard() {
    Card card = deck.draw();

    while (card.isEight()) {
        deck.addCard(card);
        deck.shuffle();                   // or the same 8 comes back
        card = deck.draw();
    }

    pile.addCard(card);
}

// One player's turn
void Game::playTurn() {
    Player& player = players[currentPlayer];
    Hand& hand = player.getHand();

    ui.showHandoff(player.getName());     // hide last hand
    ui.showTurnScreen(players, currentPlayer, pile.getTopCard(), pile.getCurrentSuit());

    bool canPlay = hand.hasPlayable(pile.getTopCard(), pile.getCurrentSuit());

    if (!canPlay) {                       // nothing to play: draw
        ui.showMustDraw();
        int draws = 0;
        while (draws < MAX_DRAWS && !canPlay) {
            if (!drawCard(player)) {
                break;                    // no cards left
            }
            draws++;
            canPlay = hand.hasPlayable(pile.getTopCard(), pile.getCurrentSuit());
        }
        if (canPlay) {
            ui.showTurnScreen(players, currentPlayer, pile.getTopCard(), pile.getCurrentSuit());
        }
    }

    if (canPlay) {
        int index = ui.askCardChoice(hand.size()) - 1;   // UI counts from 1, Hand from 0

        while (!hand.canPlayIndex(index, pile.getTopCard(), pile.getCurrentSuit())) {
            ui.showError("That card can't be played. Match the suit or rank, or play an 8.");
            index = ui.askCardChoice(hand.size()) - 1;
        }
        playCard(player, index);
    } else {
        ui.showTurnPassed(player.getName());
    }

    if (!checkCardCount()) {              // debug check
        ui.showError("DEBUG: total card count is not 52");
    }

    ui.waitForEnter();
}

// Move a card from hand to pile
void Game::playCard(Player& player, int index) {
    Card card = player.getHand().removeCard(index);
    pile.addCard(card);

    if (card.isEight() && !player.getHand().isEmpty()) {  // 8: pick a suit, skip if it won
        pile.setSuit(ui.askSuit());
    }
}

// Move a card from deck to hand
bool Game::drawCard(Player& player) {
    if (deck.isEmpty()) {                 // refill from pile
        std::vector<Card> recycled = pile.takeAllButTop();
        if (recycled.empty()) {
            return false;                 // no cards anywhere
        }
        deck.refill(recycled);
        ui.showDeckReshuffled();
    }

    Card card = deck.draw();
    player.getHand().addCard(card);
    ui.showDrawnCard(card);
    return true;
}

// Next player, wrap back to 0
void Game::nextPlayer() {
    currentPlayer = (currentPlayer + 1) % static_cast<int>(players.size());
}

// Did the current player run out of cards?
bool Game::hasWinner() const {
    if (players.empty()) {
        return false;
    }
    return players[currentPlayer].getHand().isEmpty();
}

// Clear everything for a new game
void Game::resetGame() {
    players.clear();
    deck.build();
    pile.clear();
    currentPlayer = 0;
}

// Deck + pile + hands should be 52
bool Game::checkCardCount() const {
    int total = deck.size() + pile.size();
    for (const Player& p : players) {
        total += p.getHand().size();
    }
    return total == TOTAL_CARDS;
}
