This project implements a simplified card game simulation written in C++ as part of Bilkent University’s CS201 (Fundamentals of Computer Engineering) course.
It focuses on manual memory management, class-based design, and deep copying using raw pointers — no STL containers are used.

.
├── Player.h / Player.cpp      → Player class (ID, name, hand management)
├── MagicCard.h / MagicCard.cpp → Game logic (players, deck, discard pile)
├── Pile.h / Pile.cpp          → Optional helper for card piles
├── main.cpp                   → Test file (not submitted)
└── README.md

Key Features

Fully manual dynamic array management (no STL)

Deep copy constructors and destructors

Exact console output matching assignment specification

Error handling for invalid IDs, duplicates, and empty piles
