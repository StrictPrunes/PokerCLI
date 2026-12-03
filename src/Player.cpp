#include <iostream>
#include "Player.hpp"
#include <algorithm>
#include <vector>

using namespace std;

Player::Player(Deck newHand, string newName, int newChips) : hand(newHand), name(newName), chips(newChips), bet(0), active(true), allIn(false){

}

Player::Player(string newName, int newChips) : name(newName), chips(newChips), bet(0), active(true), allIn(false){

}

Player::Player() : chips(0), bet(0), active(true), allIn(false){
}

Deck Player::highHand(const Deck& communityCards){
    vector<Card> plrHand = hand.getCards();
    vector<Card> commHand = communityCards.getCards();

    //combine hands and sort in descending order
    plrHand.insert(plrHand.end(),commHand.begin(), commHand.end());
    sort(plrHand.begin(), plrHand.end(), [](const Card &a, const Card &b) 
    { return a > b; });

    //check for 5 of the same suit
    int numSuit[4] = {0};
    int flushSuit = -1;
    int numRank[13] = {0};
    for(int i = 0; i<plrHand.size(); i++){    
        numSuit[plrHand[i].getSuit()]++;
        numRank[plrHand[i].getRank() - 1]++;

        if(numSuit[plrHand[i].getSuit()] >= 5){
            flushSuit = plrHand[i].getSuit();
        }
    }

    //check for straights
    int straightIndex = -1;
    int numStraight = 1;
    int tempIndex = 0;
    for(int i = 0; i < plrHand.size() - 1; i++){
        //check for duplicates
        if(plrHand[i].getRank() == plrHand[i+1].getRank()){
            continue;
        }

        if(plrHand[i].getRank() == 1 && plrHand.at(i+1).getRank() == 13){
            numStraight++;
        } else if(plrHand[i].getRank() == plrHand.at(i+1).getRank() + 1){
            numStraight++;
            
            if(plrHand[i+1].getRank() == 2 && plrHand[0].getRank() == 1){
                numStraight++;
            }
        } else {
            numStraight = 1;
            tempIndex = i+1;
        }

        //save index of highest card in straight
        if(numStraight >= 5){
            straightIndex = tempIndex;
            break;
        }
    }

    //if hand contains a flush and a straight, check for royal flush and straight flush
    if(flushSuit != -1 && straightIndex != -1){
        if(plrHand[straightIndex].getSuit() == flushSuit){
            if(plrHand[straightIndex].getRank() == 1){  //hand contains royal flush
                vector<Card> out(plrHand.begin(), plrHand.begin() + 5);
                Deck outs(out, 0);
                return outs;
            } else {    //hand contains straight flush
                vector<Card> out(plrHand.begin() + straightIndex, plrHand.begin() + straightIndex + 5);
                Deck outs(out, 1);
                return outs;
            }
        }
    }

    //check for four of a kind
    //check ace first
    if(numRank[0] == 4){
        vector<Card> out;
        copy_if(plrHand.begin(), plrHand.end(), back_inserter(out),
        [](Card c) { return c.getRank() == 1; });
        for(Card c : plrHand){ 
            if(c.getRank() != 1){
                out.push_back(c);
                break;
            }    
        }
        Deck outs(out, 2);
        return outs;
    }
    for(int i = 12; i >= 1; i--){
        if(numRank[i] == 4){
            vector<Card> out;
            copy_if(plrHand.begin(), plrHand.end(), back_inserter(out),
            [i](Card c) { return c.getRank() == i + 1; });
            for(Card c : plrHand){ 
                if(c.getRank() != i + 1){
                    out.push_back(c);
                    break;
                }    
            }
            Deck outs(out, 2);
            return outs;
        }
    }

    //check for full house
    int threeRank = -1;
    int pairRank1 = -1;
    int pairRank2 = -1;
    if(numRank[0] == 3){ //three aces
        threeRank = 1;
    } else if(numRank[0] == 2){ //pair of aces
        pairRank1 = 1;
    }
    for(int i = 12; i >= 1; i--){
        if(threeRank == -1 && numRank[i] == 3){
            threeRank = i+1;
        } else if(pairRank1 == -1 && numRank[i] >= 2){
            pairRank1 = i+1;
        } else if(pairRank2 == -1 && numRank[i] >= 2 && pairRank1 != -1){
            pairRank2 = i+1;
        }

        if(threeRank != -1 && pairRank1 != -1){
            vector<Card> out;

            copy_if(plrHand.begin(), plrHand.end(), back_inserter(out),
            [threeRank](Card c) { return c.getRank() == threeRank; });

            copy_if(plrHand.begin(), plrHand.end(), back_inserter(out),
            [pairRank1, &out](Card c) {if(out.size() >= 5){return false;} return c.getRank() == pairRank1; });

            Deck outs(out, 3);
            return outs;
        }
    }

    //next best is flush
    if(flushSuit != -1){
        vector<Card> out;
        copy_if(plrHand.begin(), plrHand.end(), back_inserter(out),
        [flushSuit, &out](Card c) { if(out.size() >= 5){return false;} return c.getSuit() == flushSuit; });

        Deck outs(out, 4);
        return outs;
    }

    //next is straight
    if(straightIndex != -1){
        vector<Card> out;
        int straight = 5;
        if(plrHand[straightIndex].getRank() == 5){
            straight = 4;
        }

        for(int i = straightIndex; out.size() < straight; i++){
            if(!out.empty() && out.back().getRank() == plrHand[i].getRank()){
                continue;
            }
            out.push_back(plrHand[i]);
        }
        
        if(straight == 4){
            out.push_back(plrHand[0]);
        }
        
        Deck outs(out, 5);
        return outs;
    }

    //three of a kind
    if(threeRank != -1){
        vector<Card> out;
        copy_if(plrHand.begin(), plrHand.end(), back_inserter(out),
        [threeRank](Card c) { return c.getRank() == threeRank; });
        
        for(Card c : plrHand){ 
            if(out.size() >= 5){
                break;
            } else if(c.getRank() != threeRank){
                out.push_back(c);
            }    
        }
        Deck outs(out, 6);
        return outs;
    }
    
    //two pair
    if(pairRank1 != -1 && pairRank2 != -1){
        vector<Card> out;
        copy_if(plrHand.begin(), plrHand.end(), back_inserter(out),
        [pairRank1](Card c) { return c.getRank() == pairRank1; });
  
        copy_if(plrHand.begin(), plrHand.end(), back_inserter(out),
        [pairRank2](Card c) { return c.getRank() == pairRank2; });

        for(Card c : plrHand){ 
            if(c.getRank() != pairRank1 && c.getRank() != pairRank2){
                out.push_back(c);
                break;
            }    
        }
        Deck outs(out, 7);
        return outs;
    }

    //pair
    if(pairRank1 != -1){
        vector<Card> out;
        copy_if(plrHand.begin(), plrHand.end(), back_inserter(out),
        [pairRank1](Card c) { return c.getRank() == pairRank1; });

        for(Card c : plrHand){ 
            if(out.size() >= 5){
                break;
            } else if(c.getRank() != pairRank1){
                out.push_back(c);
            }    
        }
        Deck outs(out, 8);
        return outs;
    }

    //high card
    vector<Card> out(plrHand.begin(), plrHand.begin() +5);
    return Deck(out, 9);
}

void Player::resetHand(){
    bet = 0;
    hand.burn();
    hand.burn();
}

int Player::takeBet(){
    chips -= bet;
    int giveBet = bet;
    bet = 0;
    
    return giveBet;
}

void Player::addCard(Card c){
    hand.addCard(c);
}

bool Player::makeBet(int newBet){
    if(newBet <= chips - bet){
        bet += newBet;
        return true;
    }

    return false;
}

void Player::awardChips(int win){
    chips += win;
}

void Player::displayHand(ostream& outs){
    hand.printDeck(cout);
}

void Player::setActive(bool newVal){
    active = newVal;
}

void Player::setAllIn(bool newVal){
    allIn = newVal;
}

int Player::getBet(){
    return bet;
}

int Player::getChips(){
    return chips;
}

string Player::getName(){
    return name;
}

bool Player::getActive(){
    return active;
}

bool Player::getAllIn(){
    return allIn;
}

void Player::setBet(int newVal){
    bet = newVal;
}