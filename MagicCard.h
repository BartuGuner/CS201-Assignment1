// Name       : Bartu Güner
// Student ID : 22302781
// Section    : 007
// CS201 - Homework 1

#ifndef MAGICCARD_H
#define MAGICCARD_H

#include <string>
#include "Player.h"
using std::string;

class MagicCard {
public:
    MagicCard();
    ~MagicCard();

    void addPlayer( const int playerID, const string name );
    void removePlayer( const int playerID );
    void printPlayers() const;

    void setDrawPile( const string drawPile[], const int size );
    void drawCardFromDeck( const int playerID, const int n );
    void switchHands( const int player1ID, const int player2ID );
    void listDrawPile() const;
    void listDiscardPile() const;
    void listCardsOfPlayer( const int playerID ) const;

    void play( const int playerID, const string card );

private:
    Player* userList;
    int playerCount;

    string* deck;
    int deckSize;

    string* discardPile;
    int discardSize;

    int findplayerIndexID(int id) const;

    static char cardColor(const string& c);
    static int  cardNumber(const string& c);
    static bool cardMatches(const string& played, const string& top);
    static void printArray(const string* arr, int n);

    static void appendCard(string*& arr, int& n, const string& card);
    static bool removeCardAt(string*& arr, int& n, int idx);

    void appendPlayer(const Player& p);
    void removePlayerAt(int idx);

    MagicCard(const MagicCard&) = delete;
    MagicCard& operator=(const MagicCard&) = delete;
};

#endif // MAGICCARD_H
