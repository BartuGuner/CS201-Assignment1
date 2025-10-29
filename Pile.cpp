// Name       : Bartu Güner
// Student ID : 22302781
// Section    : 007
// CS201 - Homework 1

#include "Pile.h"
#include <iostream>
using std::cout;
using std::endl;

Pile::Pile() {
    cards = nullptr;
    size = 0;
}

Pile::~Pile() {
    clear();
}

void Pile::clear() {
    if (cards != nullptr) {
        delete [] cards;
        cards = nullptr;
    }
    size = 0;
}

void Pile::setPile(const string arr[], int n) {
    clear();

    if (n > 0) {
        cards = new string[n];
        int i = 0;
        while (i < n) {
            cards[i] = arr[i];
            i = i + 1;
        }
        size = n;
    }
}

void Pile::addCard(const string& card) {

    string* newCards = new string[size + 1];
    int i = 0;
    while (i < size) {

        newCards[i] = cards[i];
        i = i + 1;
    }
    newCards[size] = card;
    if (cards != nullptr) {
        delete [] cards;
    }
    cards = newCards;
    size = size + 1;
}

bool Pile::removeCardAt(int idx) {
    if (idx < 0 || idx >= size) {
        return false;
    }

    string* newCards = nullptr;
    if (size - 1 > 0) {
        newCards = new string[size - 1];
        int i = 0;
        int j = 0;
        while (i < size) {
            if (i != idx) {
                newCards[j] = cards[i];
                j = j + 1;
            }
            i = i + 1;
        }
    }

    if (cards != nullptr) {
        delete [] cards;
    }

    cards = newCards;
    size = size - 1;
    return true;
}

int Pile::getSize() const {
    return size;
}

const string* Pile::getCards() const {
    return cards;
}

void Pile::printPile() const {
    if (size == 0) {
        cout << "Pile is empty." << endl;
        return;
    }

    cout << "[";
    int i = 0;
    while (i < size) {
        cout << cards[i];
        if (i + 1 < size) {
            cout << ", ";
        }
        i = i + 1;
    }
    cout << "]" << endl;
}
bool Pile::isEmpty() const {
    return size == 0;
}
