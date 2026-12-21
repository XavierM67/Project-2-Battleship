/* File:   Fleet.h
 * Author: Xavier McCleod, Created on December 14th, 2026
 * Purpose: Declares Fleet, the five ships that a player owns */
#ifndef FLEET_H
#define FLEET_H
#include "Ship.h"
#include "Types.h"

// Five ships of one player, held as an array of objects
class Fleet {
    private:
        Ship ships[NSHIP];   // Carrier, Battleship, Cruiser, Submarine, Destroyer
    public:
        Fleet();
        Ship &operator[](int i);
        const Ship &operator[](int i) const;
        int size() const {return NSHIP;}
        Ship *find(const Coord &p);
        bool allSunk() const;
        int afloat() const;
        void write(std::ostream &out) const;
        void read(std::istream &in);
};

#endif
