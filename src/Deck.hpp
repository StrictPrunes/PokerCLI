#pragma once

#include <iostream>
#include "Card.hpp"
#include <vector>

using namespace std;

class Deck {
    public:
        Deck();
        //initializes an empty deck
        Deck(vector<Card> c, int handType);

        Card drawTopCard();
        //draws the first card in the deck.
        //Precondition: Deck is not empty
        //Postcondition: returns the card at the end of the vector
        void addCard(Card c);
        //Adds card c to the deck
        void printDeck(ostream& outs);
        //prints the whole deck in an easy to understand format
        bool isEmpty();
        //returns true if deck is empty; else returns false
        Card findHighCard() const;
        //Precondition: Deck is not empty
        //Postcondition: returns the card with the highest rank, using suit as a tiebreaker
        void shuffle();
        //fill deck and shuffle
        void burn();
        //discard top card

        void clear();

        vector<Card> getCards() const;
        void setHandType(int newVal);
        int getHandType() const;

        friend bool operator>(const Deck& deck1, const Deck& deck2);
        friend bool operator<(const Deck& deck1, const Deck& deck2);
        friend bool operator==(const Deck& deck1, const Deck& deck2);

    private:
        vector<Card> cards;
        int numCards;
        int handType; //hand index (straight flush is 0)
};
