// Name       : Bartu Güner
// Student ID : 22302781
// Section    : 007
// CS201 - Homework 1

#ifndef PILE_H
#define PILE_H

#include <string>
using std::string;

class Pile {

public:
    Pile();
    ~Pile();

    void setPile(const string arr[], int n);
    void addCard(const string& card);
    bool removeCardAt(int idx);
    int getSize() const;
    const string* getCards() const;
    void printPile() const;
    bool isEmpty() const;

private:
    string* cards;
    int size;

    void clear();
};

#endif
