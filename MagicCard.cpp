// Name       : Bartu Güner
// Student ID : 22302781
// Section    : 007
// CS201 - Homework 1

#include "MagicCard.h"
#include <iostream>
using std::cout;
using std::endl;

char MagicCard::cardColor(const string& c){
    if (c.size() == 0) {
        return '?';//No card ? and corner case
    }
    return c[0];
}

int MagicCard::cardNumber(const string& card){
    if (card.size() <= 1) {
        return -1;
    }

    int number = 0;
    size_t i = 1;
    while (i < card.size()) {
        char ch = card[i];
        if (ch < '0' || ch > '9') return -1;
        number = number * 10 + (ch - '0');
        i = i + 1;
    }
    //Kartın sayı kısmı
    return number;
}

bool MagicCard::cardMatches(const string& played, const string& top){

    if (top.size() == 0) {
        return true;//Boş durum Everthing can be played
    }
    if (cardColor(played) == cardColor(top)) {
        return true;
    }
    if (cardNumber(played) == cardNumber(top)) {
        return true;
    }
    return false;
}

void MagicCard::printArray(const string* arr, int n){

    cout << "[";
    int i = 0;

    while (i < n) {

        cout << arr[i];
        if (i + 1 < n) {
            cout << ", ";
        }
        i = i + 1;
    }

    cout << "]";
}

void MagicCard::appendCard(string*& arr, int& n, const string& card){

    string* newC = new string[n + 1];//Sona ekle
    int i = 0;

    while (i < n) {

        newC[i] = arr[i];
        i = i + 1;
    }

    newC[n] = card;
    if (arr != nullptr) {
        delete [] arr;//Sil eskiyi
    }

    arr = newC;
    n = n + 1;
}

bool MagicCard::removeCardAt(string*& arr, int& n, int idx){

    if (idx < 0 || idx >= n) {
        return false;
    }

    string* newC = nullptr;
    if (n - 1 > 0) {
        newC = new string[n - 1];
        int i = 0;
        int j = 0;

        while (i < n) {

            if (i != idx) {
                newC[j] = arr[i];
                j = j + 1;
            }
            i = i + 1;
        }
    }
    if (arr != nullptr) {
        delete [] arr;
    }

    arr = newC;
    n = n - 1;
    return true;
}

MagicCard::MagicCard(){
    userList = nullptr;
    playerCount = 0;

    deck = nullptr;
    deckSize = 0;

    discardPile = nullptr;
    discardSize = 0;
}
//Destr
MagicCard::~MagicCard() {
    delete [] userList;
    delete [] deck;
    delete [] discardPile;
}

int MagicCard::findplayerIndexID(int id) const{

    int i = 0;
    while (i < playerCount) {

        if (userList[i].getID() == id) {
            return i;
        }
        i = i + 1;
    }
    return -1;
}

void MagicCard::appendPlayer(const Player& p){
    Player* newPlist = new Player[playerCount + 1];
    int i = 0;
    while (i < playerCount) {
        newPlist[i] = userList[i];//Deep Copy yeni
        i = i + 1;
    }
    newPlist[playerCount] = p;

    if (userList != nullptr) {
        delete [] userList;
    }
    userList = newPlist;
    playerCount = playerCount + 1;
}

void MagicCard::removePlayerAt(int idx){
    if (idx < 0 || idx >= playerCount) {
        return;
    }
    Player* newPlist = nullptr;
    if (playerCount - 1 > 0) {
        newPlist = new Player[playerCount - 1];
        int i = 0;
        int j = 0;
        while (i < playerCount) {
            if (i != idx) {
                newPlist[j] = userList[i];
                j = j + 1;
            }
            i = i + 1;
        }
    }
    if (userList != nullptr) {
        delete [] userList;
    }
    userList = newPlist;
    playerCount = playerCount - 1;
}

void MagicCard::addPlayer( const int playerID, const string name ){

    if (findplayerIndexID(playerID) != -1) {
        cout << "Cannot add player. ID " << playerID << " already exists." << endl;
        return;
    }

    Player p(playerID, name);
    appendPlayer(p);
    cout << "Added player " << name << " with ID " << playerID << "." << endl;
}

void MagicCard::removePlayer( const int playerID ){

    int idx = findplayerIndexID(playerID);

    if (idx == -1) {
        cout << "Cannot remove player. There is no player with ID " << playerID << "." << endl;
        return;
    }
    removePlayerAt(idx);
    cout << "Removed player " << playerID << "." << endl;
}

void MagicCard::printPlayers() const{
    if (playerCount == 0) {
        cout << "Cannot print players. There is no player in the game." << endl;
        return;
    }

    //Sort
    Player* copy = new Player[playerCount];
    int i = 0;
    while (i < playerCount) {
        copy[i] = userList[i];
        i = i + 1;
    }

    int a = 0;
    while (a < playerCount) {
        int minIdx = a;
        int b = a + 1;
        while (b < playerCount) {
            if (copy[b].getID() < copy[minIdx].getID()) {
                minIdx = b;
            }
            b = b + 1;
        }
        if (minIdx != a) {
            Player t = copy[a];
            copy[a] = copy[minIdx];
            copy[minIdx] = t;
        }
        a = a + 1;
    }

    cout << "Players :" << endl;
    int k = 0;
    while (k < playerCount) {
        cout << "Player " << copy[k].getID() << " : " << copy[k].getName() << endl;
        k = k + 1;
    }

    delete [] copy;
}

void MagicCard::setDrawPile( const string drawPile[], const int size ){

    if (deck != nullptr) {
        delete [] deck;
        deck = nullptr;
        deckSize = 0;
    }

    if (size > 0) {
        deck = new string[size];
        int i = 0;
        while (i < size) {
            deck[i] = drawPile[i];
            i = i + 1;
        }
        deckSize = size;
    }

    cout << "Draw pile has been initialized." << endl;
}

void MagicCard::drawCardFromDeck( const int playerID, const int n ){

    int idx = findplayerIndexID(playerID);
    if (idx == -1) {
        cout << "Cannot draw card. Player with ID " << playerID << " does not exist." << endl;
        return;
    }
    if (n < 0 || n >= deckSize) {
        cout << "Cannot draw card. The input index is not valid." << endl;
        return;
    }

    string card = deck[n];
    userList[idx].addCard(card);
    removeCardAt(deck, deckSize, n);

    cout << userList[idx].getName() << " drew card " << card << " from the draw pile." << endl;
}

void MagicCard::switchHands( const int player1ID, const int player2ID ){

    int i1 = findplayerIndexID(player1ID);
    int i2 = findplayerIndexID(player2ID);
    if (i1 == -1 || i2 == -1) {
        cout << "Cannot switch hands. One or both players do not exist." << endl;
        return;
    }

    userList[i1].swapHnd(userList[i2]);

    cout << "Switched hands between " << userList[i1].getName()<< " and " << userList[i2].getName() << "." << endl;
}

void MagicCard::listDrawPile() const{

    if (deckSize == 0) {
        cout << "Draw pile is empty." << endl;
        return;
    }
    cout << "Draw pile: ";
    printArray(deck, deckSize);
    cout << endl;
}

void MagicCard::listDiscardPile() const{
    if (discardSize == 0) {
        cout << "Discard pile is empty." << endl;
        return;
    }
    cout << "Discard pile: ";
    printArray(discardPile, discardSize);
    cout << endl;
}

void MagicCard::listCardsOfPlayer( const int playerID ) const{

    int idx = findplayerIndexID(playerID);
    if (idx == -1) {
        cout << "Cannot list cards. Player with ID " << playerID << " does not exist." << endl;
        return;
    }
    cout << "Cards of " << userList[idx].getName() << ": ";
    userList[idx].printHand();
    cout << endl;
}

void MagicCard::play( const int playerID, const string card ){

    int idx = findplayerIndexID(playerID);
    if (idx == -1) {
        cout << "There is no player with ID " << playerID << "." << endl;
        return;
    }

    //Control enough player
    bool check = userList[idx].removeCard(card);
    if (!check) {
        cout << "The player does not have " << card << " card." << endl;
        return;
    }

    string top;
    if (discardSize == 0) {
        top = "";
    } else {
        top = discardPile[discardSize - 1];
    }

    bool equal = cardMatches(card, top);

    // Kartı discard'a koy
    appendCard(discardPile, discardSize, card);

    if (equal) {
        cout << "Player " << playerID << " played " << card << "." << endl;
    } else {
        //Not equal draw
        if (deckSize > 0) {
            string drawn = deck[0];
            removeCardAt(deck, deckSize, 0);
            userList[idx].addCard(drawn);
            cout << "Player " << playerID << " played " << card << " then drew " << drawn << "." << endl;
        }
        else {
            cout << "Player " << playerID << " played " << card << " then drew " << "nothing" << "." << endl;
        }
    }

    //End state
    if (userList[idx].getHandSize() == 0) {
        cout << "The game has ended. Player " << playerID << " won." << endl;
        return;
    }
    if (deckSize == 0) {
        cout << "The game has ended. No cards remain in the draw pile." << endl;
        return;
    }
}
