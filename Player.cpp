// Name       : Bartu Güner
// Student ID : 22302781
// Section    : 007
// CS201 - Homework 1

#include "Player.h"
#include <iostream>
using std::cout;
using std::endl;

//Default C
Player::Player(){
    id = 0;
    name = "";
    hand = nullptr;
    handSize = 0;
}

//with id and name
Player::Player(int id_, const string& name_){
    id = id_;
    name = name_;
    hand = nullptr;
    handSize = 0;
}

Player::Player(const Player& other){
    id = other.id;
    name = other.name;
    hand = nullptr;
    handSize = 0;

    if (other.handSize > 0) {
        hand = new string[other.handSize];
        int i = 0;
        while (i < other.handSize) {
            hand[i] = other.hand[i];
            i = i + 1;
        }
        handSize = other.handSize;
    }
}

Player& Player::operator=(const Player& other){
    if (this != &other) {
        id = other.id;
        name = other.name;

        if (hand != nullptr) {
            delete [] hand;
            hand = nullptr;
        }
        handSize = 0;

        if (other.handSize > 0) {
            hand = new string[other.handSize];
            int i = 0;
            while (i < other.handSize) {
                hand[i] = other.hand[i];
                i = i + 1;
            }
            handSize = other.handSize;
        }
    }
    return *this;
}

Player::~Player(){
    clearHand();
}

int Player::getID() const { return id; }
string Player::getName() const { return name; }
int Player::getHandSize() const { return handSize; }
const string* Player::getHand() const { return hand; }

void Player::addCard(const string& card){
    appendCard(hand, handSize, card);
}

bool Player::removeCard(const string& card){
    int i = 0;
    while (i < handSize) {
        if (hand[i] == card) {
            return removeCardAt(hand, handSize, i);
        }
        i = i + 1;
    }
    return false;
}

void Player::clearHand(){
    if (hand != nullptr) {
        delete [] hand;
        hand = nullptr;
    }
    handSize = 0;
}

void Player::printHand() const{
    cout << "[";
    int i = 0;
    while (i < handSize) {
        cout << hand[i];
        if (i + 1 < handSize) {
            cout << ", ";
        }
        i = i + 1;
    }
    cout << "]";
}

void Player::swapHnd(Player& other){
    // Kısa yol (std::swap) kullanmıyoruz, elle yazıyoruz
    string* tmpHand = hand;
    int tmpSize = handSize;

    hand = other.hand;
    handSize = other.handSize;

    other.hand = tmpHand;
    other.handSize = tmpSize;
}

void Player::appendCard(string*& arr, int& n, const string& card){
    string* yeni = new string[n + 1];
    int i = 0;
    while (i < n) {
        yeni[i] = arr[i];
        i = i + 1;
    }
    yeni[n] = card;

    if (arr != nullptr) {
        delete [] arr;
    }
    arr = yeni;
    n = n + 1;
}

bool Player::removeCardAt(string*& arr, int& n, int idx){
    if (idx < 0 || idx >= n) {
        return false;
    }

    string* yeni = nullptr;
    if (n - 1 > 0) {
        yeni = new string[n - 1];
        int i = 0;
        int j = 0;
        while (i < n) {
            if (i != idx) {
                yeni[j] = arr[i];
                j = j + 1;
            }
            i = i + 1;
        }
    }

    if (arr != nullptr) {
        delete [] arr;
    }
    arr = yeni;
    n = n - 1;
    return true;
}
