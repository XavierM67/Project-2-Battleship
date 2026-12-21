/* File:   Ship.h
 * Author: Xavier McCleod, Created on December 14th, 2026
 * Purpose: Declares Ship, one vessel in a fleet, and ShipRec, its record in the save file */
#ifndef SHIP_H
#define SHIP_H
#include <ostream>
#include <istream>
#include "Coord.h"
#include "Serializable.h"
#include "Types.h"

/// Fixed-size record that holds one ship in the save file
struct ShipRec {
    char name[12];
    int  len,hits,row,col,dir;
};

/// One ship: name, length, damage and where it sits on the board
class Ship : public Serializable {
    private:
        char   nm[12];     ///< Ship name as a C-string
        int    len;        ///< Number of squares
        int    hits;       ///< Squares hit so far
        Coord  start;      ///< First square
        Orient dir;        ///< Direction from the first square
        static int live;   ///< Number of Ship objects that exist
    public:
        Ship();
        Ship(const char *n,int l);
        Ship(const Ship &o);
        Ship &operator=(const Ship &o);
        ~Ship();
        const char *name() const {return nm;}
        int length() const {return len;}
        int hitCount() const {return hits;}
        bool sunk() const {return len>0&&hits>=len;}
        void place(const Coord &p,Orient d);
        Coord cellAt(int i) const;
        bool covers(const Coord &p) const;
        Ship &operator++();
        void write(std::ostream &out) const override;
        void read(std::istream &in) override;
        static int alive();
        friend std::ostream &operator<<(std::ostream &out,const Ship &s);
};
#endif
