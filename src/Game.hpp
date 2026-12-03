#pragma once

#include <iostream>
#include "Player.hpp"
#include "Deck.hpp"
#include <vector>

using namespace std;

class Game {
    public:
        Game();
        Game(int newPot, int newDealer, int newCurrentRound, vector<Player> newPlayers, Deck newCommunityCards, Deck newBaseDeck);
        
        void addPlayer(Player newPlayer);
        //add a new player
        //Precondition: less than ten players in the game
        void addChips(int chip);
        //adds given chips to pot
        void addCard(Card c);
        //adds card to community cards
        int emptyPot();
        //returns pot and sets it to 0
        void displayCommunityCards(ostream& outs);
        //displays community cards
        void start();
        //deals cards to players, takes small and big blind, sets turn to player after big blind
        void bettingRound();
        //takes bets from players, sets turn to dealer
        void showdown();
        //determines which players has the best hand and awards pot to that player
        void resetRound();
        //resets the round, clears community cards, resets player hands, sets turn to dealer
        int getRound();
        //gets current round
        void newGame();
        //resets game to its default state
        void gameState();
        //displays game data like current players and their bets
        void removePlayer(int index);
        //removes a player from the game

        vector<Player> getPlayers();
        //returns current players
        int getPot();
        int getCurrentPlayer();

        static void topBanner(string page);
    private:
        int pot;
        int currentPlayer;
        int currentDealer;
        int currentRound;
        int highBet;
        vector<Player> players;
        Deck communityCards;
        Deck baseDeck;
        static vector<string> handNames;
};
