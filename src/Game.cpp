#include <iostream>
#include "Game.hpp"
#include <vector>
#include <limits>

using namespace std;

Game::Game() : pot(0), currentRound(1), currentDealer(0){
}

void Game::addPlayer(Player newPlayer){
    players.push_back(newPlayer);
}
        
void Game::addChips(int chip){
    pot += chip;
}
        
void Game::addCard(Card c){
    communityCards.addCard(c);
}
        
int Game::emptyPot(){
    int tempPot = pot; 
    pot = 0;
    return tempPot;
}
        
void Game::displayCommunityCards(ostream& outs){
    communityCards.printDeck(cout);
}
        
void Game::start(){
    baseDeck.shuffle();

    for(Player& p : players){ 
        p.addCard(baseDeck.drawTopCard());
        p.addCard(baseDeck.drawTopCard());
        p.setActive(true); 
    }

    if (players.size() >= 2) {
        players[(currentDealer+1) % players.size()].makeBet(5);
        players[(currentDealer+2) % players.size()].makeBet(10);
    }

    currentPlayer = (currentDealer + 3) % players.size();
}
        
void Game::bettingRound(){
    int highBet = 0;
    for(Player& p : players){
        if(p.getBet() > highBet) highBet = p.getBet();
    }

    bool roundOver = false;
    int activePlayers = 0;
    for(Player& p : players) {
        if(p.getActive()) activePlayers++;
    }

    // If everyone folded except one, skip betting
    if (activePlayers <= 1) {
        currentRound++;
        return; 
    }

    int i = (currentDealer + 1) % players.size();
    if (currentRound == 1) {
        i = (currentDealer + 3) % players.size();
    }

    int playersActed = 0;

    while (!roundOver) {
        if (players[i].getActive()) {
            bool validAction = false;
            
            while (!validAction) {
                
                cout << "\n========================================\n";
                cout << "--- CURRENT TABLE ---\n";
                cout << "Community Cards:\n";
                if (communityCards.isEmpty()) {
                    cout << " (None yet)\n";
                } else {
                    communityCards.printDeck(cout);
                }
                cout << "----------------------------------------\n";
                cout << "Player " << players[i].getName() << "'s turn:\n";
                cout << "Available Chips: " << players[i].getChips() - players[i].getBet() << "\n";
                cout << "Pot: " << pot << " | Highest Bet: " << highBet << " | Your Current Bet: " << players[i].getBet() << "\n";
                
            
                cout << "1. Check/Call\n2. Raise\n3. Fold\n4. View Your Cards\n\nAction: ";
                
                int ins;
                // Protect against invalid inputs (like typing letters) which causes skipping
                if (!(cin >> ins)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid input. Please enter a number.\n";
                    continue;
                }

                if (ins == 1) {
                    int toCall = highBet - players[i].getBet();
                    if (toCall > 0) {
                        if (toCall <= players[i].getChips() - players[i].getBet()) {
                            players[i].makeBet(toCall);
                            cout << "> Called " << toCall << " chips.\n";
                        } else {
                            // All-in
                            int allIn = players[i].getChips() - players[i].getBet();
                            players[i].makeBet(allIn);
                            cout << "> Went all-in with " << allIn << " chips.\n";
                        }
                    } else {
                        cout << "> Checked.\n";
                    }
                    validAction = true;
                    playersActed++;
                    
                } else if (ins == 2) {
                    cout << "Enter total raise amount (must be > " << highBet << "): ";
                    int raiseTo;
                    if (!(cin >> raiseTo)) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        continue;
                    }
                    
                    if (raiseTo > highBet && raiseTo <= players[i].getChips()) {
                        int toAdd = raiseTo - players[i].getBet();
                        players[i].makeBet(toAdd);
                        highBet = raiseTo;
                        cout << "> Raised to " << highBet << " chips.\n";
                        validAction = true;
                        playersActed = 1; // Reset actions because everyone else must now respond to the new raise
                    } else {
                        cout << "Invalid raise amount. You don't have enough chips or it's not higher than the current bet.\n";
                    }
                    
                } else if (ins == 3) {
                    players[i].setActive(false);
                    cout << "> Folded.\n";
                    validAction = true;
                    activePlayers--;
                    
                } else if (ins == 4) {
                
                    cout << "\n--- YOUR CARDS ---\n";
                    players[i].displayHand(cout);
                    cout << "------------------\n";
                }
            }
        }

        // Check if the betting round is over
        if (activePlayers <= 1) {
            roundOver = true;
        } else {
            bool allMatched = true;
            for (Player& p : players) {
                // If an active player hasn't matched the high bet (and isn't all-in)
                if (p.getActive() && p.getBet() != highBet && p.getChips() > p.getBet()) {
                    allMatched = false;
                    break;
                }
            }
            // Round ends if everyone has matched the bet AND everyone has had at least one turn
            if (allMatched && playersActed >= activePlayers) {
                roundOver = true;
            }
        }

        if (!roundOver) {
            i = (i + 1) % players.size();
        }
    }

    // Collect all bets into the pot at the end of the round
    for(Player& p : players){
        pot += p.takeBet();
    }

    baseDeck.burn();

    // Deal community cards based on the round
    if(currentRound == 1){
        addCard(baseDeck.drawTopCard());
        addCard(baseDeck.drawTopCard());
        addCard(baseDeck.drawTopCard());
    } else if(currentRound != 4){
        addCard(baseDeck.drawTopCard());
    }
    currentRound++; 
}

void Game::showdown(){
    int winner = 0;

    for(int i = 1; i < players.size(); i++){
        // Only compare active players who haven't folded
        if(players[i].getActive() && players[i].highHand(communityCards) > players[winner].highHand(communityCards)){
            winner = i;
        }
    }

    cout << "\n*** WINNER: " << players[winner].getName() << " wins pot of " << pot << " chips! ***\n";
    
    players[winner].awardChips(emptyPot());
}

void Game::resetRound(){
    communityCards.clear();
    currentRound = 1;
    currentDealer = (currentDealer + 1) % players.size();
    for(Player& p : players){
        p.resetHand();
    }
}

vector<Player> Game::getPlayers(){
    return players;
}

int Game::getPot(){
    return pot;
}

int Game::getCurrentPlayer(){
    return currentPlayer;
}
