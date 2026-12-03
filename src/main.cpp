#include <iostream>
#include "Game.hpp"
#include "Player.hpp"
#include <iomanip>
#include <limits>

using namespace std;

int startScreen(int& contGame, bool prevGame);
void rules();
void playerCreation(const vector<Player>& players, Game& game);
int startSelection(int& contGame, bool& prevGame, Game& game);
void gameOverScreen(vector<Player> players);

int main(){
    Game game;
    bool prevGame = false;

    cout << "\33[?1049h"; //enter alternate screen buffer window

    int contGame = 2;
    int ins = startSelection(contGame, prevGame, game);

    while(ins != 4){
        playerCreation(game.getPlayers(), game);

        cin.ignore(numeric_limits<streamsize>::max(),'\n');
        
        game.start(); 
        int curr = game.getRound();
        while(curr < 5){
            game.bettingRound();
            curr = game.getRound();
        }
        
        game.showdown(); 
        
        vector<Player> players = game.getPlayers();
        bool gameOver = false;
        for(Player& player : players){
            if(player.getChips() <= 0){
                gameOver = true;
                break;
            }
        }

        if(gameOver){
            gameOverScreen(players);
            prevGame = false;
            ins = startSelection(contGame, prevGame, game);
            continue;
        }

        game.resetRound(); 
        cout << "\nWould you like to:\n1. Continue to next round.\n2. Return to main menu.\n";
        while (!(cin >> contGame) || contGame < 1 || contGame > 2) {
            cout << "Invalid input. Please enter a valid number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');    
        }

        prevGame = true;
        if(contGame == 2){
            ins = startSelection(contGame, prevGame, game);
        }   
    }
    
    cout << "\33[?1049l"; //exit alternate screen buffer window
    
    return 0;
}

void gameOverScreen(vector<Player> players){
    Game::topBanner("GAME OVER");
    cout << "Game over!\n\n";
    for(Player& player : players){
        if(player.getChips() <= 0){
            cout << player.getName() << " lost due to having no chips left.\n";
        }
    }
    cout << "\nPlayers remaining with chips:\n";
    bool remainingPlayers = false;
    for(Player& player : players){
        if(player.getChips() > 0){
            cout << player.getName() << ": " << player.getChips() << " chips\n";
            remainingPlayers = true;
        }
    }
    if(!remainingPlayers){
        cout << "None\n";
    }
    cout << "\nPress ENTER to return to the main menu...\n";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

int startScreen(int& contGame, bool prevGame){
    Game::topBanner("WELCOME");
    cout << "WElCOME TO THE POKER CLI!\n\n";
    cout << "Please select one of the following options:\n";
    if(!prevGame){
        cout << "1. New Game\n2. Continue Game(No previous game found)\n3. Rules\n4. Exit\n\n";
    } else {
        cout << "1. New Game\n2. Continue Game\n3. Rules\n4. Exit\n\n";
    }
    
    int ins;
    while (!(cin >> ins) || ins > 4 || ins < 1) {
        cout << "Invalid input. Please enter a valid number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');    
    }

    if(ins ==2){
        if(prevGame == false){
            cout << "No previous game found. Please make another selection. \n";
            while (!(cin >> ins) || ins > 4 || ins < 1 || ins == 2) {
                cout << "No previous game found. Please make another selection. \n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');    
            }
        } else {
            contGame = 1;
        }
    }
    return ins;
}


void rules(){
    Game::topBanner("POKER RULES");

    cout << "======================= HOW TO PLAY =======================\n\n";

    cout << "1. Check:\n";
    cout << "   Pass the action to the next player without betting.\n\n";

    cout << "2. Bet:\n";
    cout << "   Put chips into the pot to start the betting for the round.\n\n";

    cout << "3. Call:\n";
    cout << "   Match the current highest bet by putting in enough chips.\n\n";

    cout << "4. Raise:\n";
    cout << "   Increase the current bet, forcing other players to either match the new amount, raise again, or fold.\n\n";

    cout << "5. Fold:\n";
    cout << "   Give up your hand and leave the current round. Any chips already contributed to the pot are forfeited.\n\n";

    cout << "======================= GAME TERMS ========================\n\n";

    cout << "6. Blinds:\n";
    cout << "   Forced bets made before the cards are dealt. The player left of the dealer posts the Small Blind, and the next player posts the Big Blind.\n\n";

    cout << "7. Pot:\n";
    cout << "   The total amount of chips bet by all players during a hand.\n\n";

    cout << "8. Dealer Button:\n";
    cout << "   Indicates the dealer position and moves clockwise after each hand. It determines who posts the blinds.\n\n";

    cout << "9. Community Cards:\n";
    cout << "   Five shared cards placed face-up in the middle of the table. All remaining players can use these cards to make their hand.\n\n";

    cout << "======================= HAND RANKINGS =====================\n\n";

    cout << "From strongest to weakest:\n";
    cout << "1. Royal Flush       - A, K, Q, J, 10 of the same suit.\n";
    cout << "2. Straight Flush    - Five consecutive cards of the same suit.\n";
    cout << "3. Four of a Kind    - Four cards of the same rank.\n";
    cout << "4. Full House        - Three of a kind and a pair.\n";
    cout << "5. Flush             - Five cards of the same suit.\n";
    cout << "6. Straight          - Five consecutive cards.\n";
    cout << "7. Three of a Kind   - Three cards of the same rank.\n";
    cout << "8. Two Pair          - Two different pairs.\n";
    cout << "9. One Pair          - Two cards of the same rank.\n";
    cout << "10. High Card        - No combination; highest card wins.\n\n";

    cout << "============================================================\n";
    cout << "Press ENTER to return to the main menu...\n";

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}


int startSelection(int& contGame, bool& prevGame, Game& game){
    int ins = -1;

    while(ins != 2 && ins != 4){
        ins = startScreen(contGame, prevGame); 

        if(ins == 1) {
            game.newGame();
            prevGame = false;
            break;
        } else if(ins == 3) {
            rules();
        }
    }
    return ins;
}

void playerCreation(const vector<Player>& players, Game& game){
    Game::topBanner("PLAYER CREATION");
    cout << "WELCOME TO PLAYER CREATION\n\nCurrent Players\n";
    for(Player p : players){
        cout << p.getName() << ": " << p.getChips() << " Chips\n";
    }
    cout << "----------------------------------------------------------------\n";
    char cont = 'Y';
    if(players.size() >= 2){
        cout << "\nAdd another player? (Y/N) ";
        while (!(cin >> cont) || cont != 'Y' && cont != 'y' && cont != 'N' && cont != 'n') {
            cout << "\nPlease select Y/N\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
            cout << "\nAdd another player? (Y/N) ";
        }
    } else {
        cont = 'Y';
        cout << "\n**Please add at least 2 players**\n";
    }

    if(cont == 'Y' || cont == 'y'){
        string name;
        int chips;
        cout << "\nCreating a new player...\nEnter name: ";
        cin.ignore(numeric_limits<streamsize>::max(),'\n');
        getline(cin, name);
        cout << "Enter chips: ";
        while (!(cin >> chips) || chips <= 0) {
            cout << "Invalid input. Please enter a valid number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');    
        }
        game.addPlayer(Player(name, chips));
        playerCreation(game.getPlayers(), game);
    }
}
