#include "Deck.hpp"

using namespace std;
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <vector>

Deck::Deck() {
    numCards = 0;
    handType = -1;
}

Deck::Deck(vector<Card> c, int handType) : cards(c), handType(handType){
    numCards = c.size(); // ensure numCards is updated
}

Card Deck::drawTopCard(){
    Card top = cards[numCards - 1];
    cards.pop_back();

    numCards--;
    return top;
}

void Deck::addCard(Card c){
    
    cards.push_back(c);
    numCards++;

}

void Deck::printDeck(ostream& outs){
    for(int i = 0; i < numCards; i ++){
        outs << cards[i] << endl;
    }

}

bool Deck::isEmpty(){
    return numCards == 0;

}

Card Deck::findHighCard() const {

    if(numCards != 0){
        Card high = cards[0];

        for(int i  = 1; i < numCards; i ++){
            if (cards[i] > high){
                high = cards[i];
            }
        }
        return high;
    }else{
        return Card();
    }
    
}

void Deck::shuffle(){
    cards.clear(); // prevents deck from dulicating to many cards
    numCards = 52;
    for (int i = 0; i < 4; i++){
        for (int n = 1; n < 14; n++){
            cards.push_back(Card(n, i));
        }
    }

    srand(time(nullptr));
    for (int i  = 0; i < numCards; i++){
        int r = rand() % 52;
        Card temp = cards[i];

        cards[i] = cards[r]; // fixed out of bounds (r-1 could be -1)
        cards[r] = temp;

    }

}

void Deck::burn(){
    if (!cards.empty()) {
        cards.pop_back();
        numCards--;
    }
}

void Deck::clear() {
    cards.clear();
    numCards = 0;
}

vector<Card> Deck::getCards() const{
    return cards;
}

void Deck::setHandType(int newVal){
    handType = newVal;
}

int Deck::getHandType() const{
    return handType;
}

bool operator>(const Deck& d1, const Deck& d2){
    if(d1.handType != d2.handType){
        return d1.handType < d2.handType;
    }

    for (size_t i = 0; i < d1.cards.size() && i < d2.cards.size(); ++i) {
        if (d1.cards[i].getRank() > d2.cards[i].getRank()) return true;
        if (d2.cards[i].getRank() > d1.cards[i].getRank()) return false;
    }
    return false;
}

bool operator<(const Deck& d1, const Deck& d2){
    return d2 > d1;
}

bool operator==(const Deck& deck1, const Deck& deck2){
    if (deck1.handType != deck2.handType || deck1.cards.size() != deck2.cards.size()) {
        return false;
    }
    for (size_t i = 0; i < deck1.cards.size(); ++i) {
        if (deck1.cards[i].getRank() != deck2.cards[i].getRank()) {
            return false;
        }
    }
    return true;
}
