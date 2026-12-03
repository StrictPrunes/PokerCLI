#include <iostream>
#include "Game.hpp"
#include <vector>
#include <limits>
#include <iomanip>

using namespace std;

vector<string> Game::handNames = {"Royal Flush", "Straight Flush", "Four of a Kind", "Full House", "Flush", "Straight", "Three of a Kind", "Two Pair", "Pair", "High Card"};

Game::Game() : pot(0), currentRound(1), currentDealer(0), highBet(0){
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
    }

    
}
        
void Game::bettingRound(){

    bool check = false;
    bool end = false;
    int lastRaise = 0;
    int count = 0;

     for(int i = 0; i < players.size(); i++){
        if(players[i].getActive()){
           count++;
        }
    }
    if(count < 2){
            currentRound = 5;
            return;
        }

    if(currentRound == 1){
        if (players.size() >= 2) {
            if(5 <= players[(currentDealer+1) % players.size()].getChips() - players[(currentDealer+1) % players.size()].getBet()){
                players[(currentDealer+1) % players.size()].makeBet(5);
            } else {
                players[(currentDealer+1) % players.size()].makeBet(players[(currentDealer+1) % players.size()].getChips() - players[(currentDealer+1) % players.size()].getBet());
                cout << "Bet max amount player can bet: " << players[(currentDealer+1) % players.size()].getBet() << endl;
                cout << "Player can win up to this amount" << endl;
                players[(currentDealer+1) % players.size()].setActive(false);
                players[(currentDealer+1) % players.size()].setAllIn(true);
            }
            if(10 <= players[(currentDealer+2) % players.size()].getChips() - players[(currentDealer+2) % players.size()].getBet()){
                players[(currentDealer+2) % players.size()].makeBet(10);
            } else {
                players[(currentDealer+2) % players.size()].makeBet(players[(currentDealer+2) % players.size()].getChips() - players[(currentDealer+2) % players.size()].getBet());
                cout << "Bet max amount player can bet: " << players[(currentDealer+2) % players.size()].getBet() << endl;
                cout << "Player can win up to this amount" << endl;
                players[(currentDealer+2) % players.size()].setActive(false);
                players[(currentDealer+2) % players.size()].setAllIn(true);
            }
        }
    }
    pot = 0;
    for(int i = 0; i < players.size(); i++){
        if(players[i].getBet() > highBet){
            highBet = players[i].getBet();
        }
        pot += players[i].getBet();
    }
    
    int ins = -1;
    do{
        for(int j = 0; j < players.size(); j++){
            int i = (currentDealer+j+1) % players.size();
            if(players[i].getActive() && players[i].getChips() - players[i].getBet() > 0){
                bool check2 = false;
                string round;
                if(currentRound == 1){
                    round = "Preflop - " + players[i].getName() + "'s turn";
                } else if(currentRound == 2){
                    round = "Flop - " + players[i].getName() + "'s turn";
                } else if(currentRound == 3){
                    round = "Turn - " + players[i].getName() + "'s turn";
                } else {
                    round = "River - " + players[i].getName() + "'s turn";
                }
                Game::topBanner(round);
                gameState();
                
                if(ins == 1){
                    cout << "\nPrevious player called.\n";
                } else if (ins == 2){
                    cout << "\nPrevious player raised.\n";
                }

                cout << "\n\nPlayer " << players[i].getName() << "'s turn:\n";
                
                while(!check2){
                    
                    cout << "1. Check/Call\n2. Raise\n3. Fold\n4. View Your Cards\n\nAction: ";
                    
                    while (!(cin >> ins) || ins > 4 || ins < 1) {
                        cout << "Invalid input. Please enter a number.\n";
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');    
                    }

                    if(ins == 1){
                        if(players[i].getBet() == highBet){
                            check2 = true;
                        }else if(highBet >  players[i].getBet()){
                            int bet = highBet - players[i].getBet();
                            if(bet <= players[i].getChips() - players[i].getBet()){
                                players[i].makeBet(bet);
                                cout << "Matched highest Bet: " << highBet << endl;
                                check2 = true;
                                pot += bet;
                            } else {
                                players[i].makeBet(players[i].getChips() - players[i].getBet());
                                cout << "Bet max amount player can bet: " << players[i].getBet() << endl;
                                cout << "Player can win up to this amount" << endl;
                                check2 = true;
                                players[i].setActive(false);
                                players[i].setAllIn(true);
                                pot += players[i].getChips() - players[i].getBet();
                            }
                        }
                    }else if(ins == 2){
                        int bet;
                        cout << "Input your bet: ";
                        while (!(cin >> bet) || bet <= 0) {
                            cout << "Invalid input. Please enter a number.\n";
                            cin.clear();
                            cin.ignore(numeric_limits<streamsize>::max(), '\n');                            
                        }
                        if(bet + players[i].getBet() > highBet && bet + players[i].getBet() - highBet >= lastRaise && bet + highBet - players[i].getBet() <= players[i].getChips() - players[i].getBet()){
                            players[i].makeBet(bet + highBet - players[i].getBet());
                            lastRaise = players[i].getBet() - highBet;
                            highBet = players[i].getBet();
                            cout << "New highest Bet: " << highBet << endl;
                            check2 = true;
                            pot += bet;
                        } else{
                            cout << "Bet is too high, or not >= the last raise" << endl;
                        }

                    }else if(ins == 3){
                        players[i].setActive(false);
                        check2 = true; // break out of the inner while loop

                    }else if(ins == 4){
                        Game::topBanner(players[i].getName() + "'s Cards");
                        cout << "\n--- YOUR CARDS ---\n";
                        players[i].displayHand(cout);
                        cout << "------------------\n";
                        cout << "Press ENTER to return to the choice selection...\n";
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cin.get();
                        topBanner(round);
                        gameState();
                    }

                }
            }
            int folded = 0;
            for(int n = 0; n < players.size(); n++){
              if(players[n].getActive() || players[n].getAllIn()){
                  folded++;
                }
            }
            if(folded == 1){
                currentRound = 4;
                j = 10;
                end = true;
            }
        }

        check = false;
        for(int j = 0; j < players.size(); j++){

            if(players[j].getBet() != highBet && players[j].getActive()){
                check = true;
            }
        }

    } while(check && !end);

    baseDeck.burn();

    if(currentRound == 1){
        addCard(baseDeck.drawTopCard());
        addCard(baseDeck.drawTopCard());
        addCard(baseDeck.drawTopCard());
    } else if(currentRound != 4){
        addCard(baseDeck.drawTopCard());
    }
    currentRound++; // increment the round after dealing cards
    currentDealer++;
}

void Game::showdown(){
    int winner = -1;
    int winnerCount = 0;
    pot = 0;
    int allInPlayer = 0;

    while(communityCards.getCards().size() < 5){
        addCard(baseDeck.drawTopCard());
    }

    Game::topBanner("Showdown");
    gameState();

    for (int i = 0; i < players.size(); i++) {
    if (players[i].getActive() || players[i].getAllIn() && players[i].getChips() > 0) {

        cout << "\n---" << players[i].getName() << "'s CARDS ---\n";
        players[i].displayHand(cout);
        cout << "Best hand is a " << handNames[players[i].highHand(communityCards).getHandType()] << endl;
        cout << "------------------\n";
        
        if (winner == -1 || players[i].highHand(communityCards) > players[winner].highHand(communityCards)) {
            winner = i;
        }
    }
    }

    if (winner == -1) {
        return;
    }

     for (int i = 0; i < players.size(); i++) {
        if(players[i].highHand(communityCards) == players[winner].highHand(communityCards)){
            winnerCount++;
            if(players[i].getAllIn()){
                allInPlayer++;
            }
        }
     }

    if(winnerCount == 1 || allInPlayer == 0){

        if(players[winner].getAllIn() == true){
            cout << players[winner].getName() << " didn't have enough to match the bet, but will win a partial amount" << endl;
            players[winner].setActive(true);
            players[winner].setAllIn(false);

            for(int i = 0; i < players.size(); i++){
            if(players[i].getActive() || players[i].getAllIn()){
            int refund = players[i].getBet() - players[winner].getBet();
                if(refund > 0){
                    int temp = players[i].getBet() - refund;
                    players[i].setBet(temp);
                }
            pot += players[i].takeBet();
            }
        }
        }

        for(int i = 0; i < players.size(); i++){      
            pot += players[i].takeBet();
            
        }

        for(int i = 0; i < players.size(); i++){
            if(players[i].highHand(communityCards) == players[winner].highHand(communityCards)){
                cout << "\n*** WINNER: " << players[i].getName() << " wins " << pot / winnerCount << " chips! ***\n";
                players[i].awardChips(pot / winnerCount);
            }
        }

        
    } else {
        int winnerPot = 0;
        int tempPot = 0;
        int highBet = 0;
        for(int i = 0; i < players.size(); i++){
            if(players[i].highHand(communityCards) == players[winner].highHand(communityCards)){
                winnerPot += players[i].getBet();
                if(players[i].getBet() > highBet){
                    highBet = players[i].getBet();
                }
            }
        }
        for(int i = 0; i < players.size(); i++){
            int refund = players[i].getBet() - highBet;
                if(refund > 0){
                    int temp = players[i].getBet() - refund;
                    players[i].setBet(temp);
                }   
            tempPot += players[i].getBet();
        }
        for(int i = 0; i < players.size(); i++){
            if(players[i].highHand(communityCards) == players[winner].highHand(communityCards)){
                cout << "\n*** WINNER: " << players[i].getName() << " wins " << tempPot * (players[i].getBet() / winnerPot) << " chips! ***\n";
                players[i].awardChips(tempPot * (players[i].getBet() / winnerPot));
            }
        }
        for(int i = 0; i < players.size(); i++){      
            pot += players[i].takeBet();
            
        }

    }

    pot = 0;
     for(int i = 0; i < players.size(); i++){
        if(players[i].getChips() <= 0){
            players[i].setActive(false);
        } else {
            players[i].setActive(true);
        }
        players[i].setAllIn(false);
     }
}

void Game::resetRound(){
    communityCards.clear();
    currentRound = 1;
    currentDealer = (currentDealer + 1) % players.size();
    for(Player& p : players){
        p.resetHand();
    }
    highBet = 0;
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

 int Game::getRound(){
    return currentRound;
 }

void Game::newGame(){
    pot = 0;
    highBet = 0;
    currentDealer = 0;
    currentRound = 1;
    players.clear();
    communityCards.clear();
    baseDeck.clear();
}

void Game::topBanner(string page){
    string disp = "POKER CLI - " + page + "\n";
    cout << "\033[2J\033[1;1H";
    cout << "======================================================================================================================\n";
    cout << right << setw(59) << disp;
    cout << "======================================================================================================================\n";
}

void Game::gameState(){
    cout << "--- Community Cards ---\n";
    if (communityCards.isEmpty()) {
        cout << " (None yet)\n";
    } else {
        communityCards.printDeck(cout);
    }
    cout << "----------------------------------------\n";
    for(int k = 0; k < players.size(); k++){
        cout << "Player " << k+1 << ": " << players[k].getName();
        cout << " | Available Chips: " << players[k].getChips() - players[k].getBet() << " | Current Bet: " << players[k].getBet()<< "\n";;                    
    }
    cout << "Pot: " << pot << " | Highest Bet: " << highBet << endl;
}