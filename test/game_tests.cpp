#include "catch.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include "Deck.hpp"
#include "Card.hpp"

using namespace std;

TEST_CASE("game start with two players"){
    Game g;
    g.addPlayer(Player("p1", 100));
    g.addPlayer(Player("p2", 100));

    g.start();

    vector<Player> p = g.getPlayers();

    REQUIRE(g.getPot() == 15);
    REQUIRE(g.getCurrentPlayer() == 1);
}

TEST_CASE("showdown test"){
    Player p1(Deck({Card(6,1), Card(1,2)}, -1), "p1", 100), p2(Deck({Card(1,1), Card(1,2)}, -1), "p2", 100);
    Deck commCards;
    for(int i = 1; i <= 5; i++){
        commCards.addCard(Card(i, (i - 1) % 4)); //community cards of rank 1, 2, 3, 4, 5 of increasing suit
    }

    Game g(100, 1, 3, {p1,p2}, commCards, Deck());

    g.showdown();

    REQUIRE(g.getPlayers()[0].getChips() == 200);
    REQUIRE(g.getPlayers()[1].getChips() == 100);
}