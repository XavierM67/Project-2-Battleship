/* File:   Board.cpp
 * Author: Xavier McCleod, Created on December 14th, 2026
 * Purpose: Implements Board class */
#include "Board.h"
#include "Exceptions.h"
using namespace std;

/// Creates board of SIZE by SIZE empty cells.
Board::Board():g(SIZE,SIZE,EMPTY){
}
/// Returns what is on a square
Cell Board::at(const Coord &p) const {
    return g(p.row(),p.col());
}
/// Sets what is on a square
void Board::put(const Coord &p,Cell v){
    g(p.row(),p.col())=v;
}
/// Returns true if ship fits on board without touching another ship
bool Board::canPlace(const Ship &s) const {
    for(int i=0;i<s.length();i++){
        Coord p=s.cellAt(i);
        if(!p.inBounds()||at(p)!=EMPTY)return false;
    }
    return true;
}
/// Marks ship's squares on board, returning false (and changing nothing) if it does not fit
bool Board::place(const Ship &s){
    if(!canPlace(s))return false;
    for(int i=0;i<s.length();i++)put(s.cellAt(i),SHIP);
    return true;
}
/// Sets every cell back to EMPTY.
void Board::clear(){
    g.fill(EMPTY);
}
/// Returns character used to draw a cell on the screen
char Board::symbol(int r,int c) const {
    static const char sym[]={'.','S','X','o','#'};
    return sym[g(r,c)];
}
/// Writes cells to a binary stream as plain integers
void Board::write(ostream &out) const {
    Grid<int> raw(SIZE,SIZE,0);
    for(int r=0;r<SIZE;r++)
        for(int c=0;c<SIZE;c++)raw(r,c)=g(r,c);
    raw.write(out);
}
/// Reads cells from a binary stream, throwing FileError if a value is not a valid cell
void Board::read(istream &in){
    Grid<int> raw(SIZE,SIZE,0);
    raw.read(in);
    if(!in)throw FileError("Board is too short.");
    for(int r=0;r<SIZE;r++)
        for(int c=0;c<SIZE;c++)
            if(raw(r,c)<EMPTY||raw(r,c)>SANK)throw FileError("Board holds a bad value.");
    for(int r=0;r<SIZE;r++)
        for(int c=0;c<SIZE;c++)g(r,c)=static_cast<Cell>(raw(r,c));
}
