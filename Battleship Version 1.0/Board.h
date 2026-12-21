/* File:   Board.h
 * Author: Xavier McCleod, Created on December 14th, 2026
 * Purpose: Declares Board, one 10 by 10 grid of cells */
#ifndef BOARD_H
#define BOARD_H
#include "Grid.h"
#include "Serializable.h"
#include "Ship.h"
#include "Types.h"

/// One board of cells, either a player's own ships or shots fired at the enemy
class Board : public Serializable {
    private:
        Grid<Cell> g;   ///< Cells (aggregation of a Grid)
    public:
        Board();
        Cell at(const Coord &p) const;
        void put(const Coord &p,Cell v);
        bool canPlace(const Ship &s) const;
        bool place(const Ship &s);
        int count(Cell v) const {return g.count(v);}
        void clear();
        char symbol(int r,int c) const;
        void write(std::ostream &out) const override;
        void read(std::istream &in) override;
};
#endif
