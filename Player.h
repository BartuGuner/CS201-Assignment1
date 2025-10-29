// Name       : Bartu Güner
// Student ID : 22302781
// Section    : 007
// CS201 - Homework 1

#ifndef PLAYER_H
#define PLAYER_H

#include <string>
using std::string;

class Player {
public:
    Player();                                     //Default
    Player(int id, const string& name);           //Create with Id and name
    Player(const Player& other);                  //Deep copy
    Player& operator=(const Player& other);
    ~Player();                                    //Destroyer

    //Getters
    int getID() const;
    string getName() const;
    int getHandSize() const;
    const string* getHand() const;

    void addCard(const string& card);
    bool removeCard(const string& card);
    void clearHand();
    void printHand() const;

    void swapHnd(Player& other);

private:
    int id;
    string name;
    string* hand;
    int handSize;

    static void appendCard(string*& arr, int& n, const string& card);
    static bool removeCardAt(string*& arr, int& n, int idx);
};

#endif // PLAYER_H
