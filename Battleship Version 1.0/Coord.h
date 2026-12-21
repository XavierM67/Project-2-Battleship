/* File:   Coord.h
 * Author: Xavier McCleod, Created on December 14th, 2026
 * Purpose: Declares Coord, one square on the board (row and column) */
#ifndef COORD_H
#define COORD_H
#include <string>
#include <ostream>

/// One square on a board, with comparison, addition and stream operators
class Coord {
    private:
        int r;   ///< Row, 0 to SIZE-1
        int c;   ///< Column, 0 to SIZE-1
    public:
        static const int DR[4];   ///< Row steps: up, down, left, right
        static const int DC[4];   ///< Column steps: up, down, left, right
        Coord():r(0),c(0){}
        Coord(int row,int col):r(row),c(col){}
        int row() const {return r;}
        int col() const {return c;}
        bool inBounds() const;
        Coord step(int d) const;
        std::string label() const;
        static Coord fromText(const std::string &s);
        bool operator==(const Coord &o) const;
        bool operator!=(const Coord &o) const;
        bool operator<(const Coord &o) const;
        Coord operator+(const Coord &o) const;
        friend std::ostream &operator<<(std::ostream &out,const Coord &p);
};
#endif
