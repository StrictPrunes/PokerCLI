#include "catch.hpp"
#include "Deck.hpp"
#include "Card.hpp"
#include "Player.hpp"

using namespace std;

TEST_CASE("shuffle test"){
    Deck d;
    d.shuffle();
    d.printDeck(cout);
}

TEST_CASE("overloaded greater than"){
    Deck d1({Card(1,1), Card(13, 1), Card(12,1), Card(11,1), Card(10,1)}, 0); //royal flush
    Deck d2({Card(1,0), Card(2,1), Card(4,2), Card(9,2), Card(10,1)}, 9); //high card

    REQUIRE(d1 > d2);
}

TEST_CASE("overloaded greater than with high hand"){
    Player p1(Deck({Card(6,1), Card(1,2)}, -1), "p1", 100), p2(Deck({Card(1,1), Card(1,2)}, -1), "p2", 100);
    Deck communityCards;
    for(int i = 1; i <= 5; i++){
        communityCards.addCard(Card(i, (i - 1) % 4)); //community cards of rank 1, 2, 3, 4, 5 of increasing suit
    }

    REQUIRE(p1.highHand(communityCards) > p2.highHand(communityCards));
}