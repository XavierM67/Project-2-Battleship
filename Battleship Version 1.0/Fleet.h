/* File:   Fleet.h
 * Author: Xavier McCleod, Created on December 14th, 2026
 * Purpose: Declares Fleet, the five ships that a player owns */
#ifndef FLEET_H
#define FLEET_H
#include "Ship.h"
#include "Serializable.h"
#include "Types.h"

/// Five ships of one player, held as an array of objects
class Fleet : public Serializable {
    private:
        Ship ships[NSHIP];   ///< Carrier, Battleship, Cruiser, Submarine, Destroyer
    public:
        Fleet();
        Ship &operator[](int i);
        const Ship &operator[](int i) const;
        int size() const {return NSHIP;}
        Ship *find(const Coord &p);
        bool allSunk() const;
        int afloat() const;
        void write(std::ostream &out) const override;
        void read(std::istream &in) override;
        friend std::ostream &operator<<(std::ostream &out,const Fleet &f);
};
#endif
