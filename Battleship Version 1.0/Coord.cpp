/* File:   Coord.cpp
 * Author: Xavier McCleod, Created on December 14th, 2026
 * Purpose: Implements Coord class */
#include <cstdlib>
#include "Coord.h"
#include "Types.h"
#include "Utils.h"
#include "Exceptions.h"
using namespace std;

const int Coord::DR[4]={-1,1,0,0};
const int Coord::DC[4]={0,0,-1,1};

/// Returns true if the square is on the board
bool Coord::inBounds() const {
    return r>=0&&r<SIZE&&c>=0&&c<SIZE;
}
/// Returns neighboring square in direction d (0 up, 1 down, 2 left, 3 right)
Coord Coord::step(int d) const {
    d=clampTo(d,0,3);
    return Coord(r+DR[d],c+DC[d]);
}
/// Returns the square as text, such as B7
string Coord::label() const {
    return string(1,static_cast<char>('A'+c))+to_string(r+1);
}
/// Converts text such as b7 or J10 to a square, or throws InputError
Coord Coord::fromText(const string &s){
    if(s.size()<2||s.size()>3)throw InputError("Invalid coordinate.");
    char letter=upper(s[0]);
    if(letter<'A'||letter>='A'+SIZE)throw InputError("Invalid coordinate.");
    for(size_t i=1;i<s.size();i++)
        if(!isdigit(static_cast<unsigned char>(s[i])))throw InputError("Invalid coordinate.");
    int row=atoi(s.c_str()+1);
    if(row<1||row>SIZE)throw InputError("Invalid coordinate.");
    return Coord(row-1,letter-'A');
}
/// Returns true if both squares have same row and column
bool Coord::operator==(const Coord &o) const {
    return r==o.r&&c==o.c;
}
/// Returns true if the squares are different
bool Coord::operator!=(const Coord &o) const {
    return !(*this==o);
}
/// Orders squares by row and then by column
bool Coord::operator<(const Coord &o) const {
    return r<o.r||(r==o.r&&c<o.c);
}
/// Returns the square found by adding the rows and the columns
Coord Coord::operator+(const Coord &o) const {
    return Coord(r+o.r,c+o.c);
}
/// Prints a square as text, such as B7
ostream &operator<<(ostream &out,const Coord &p){
    return out<<static_cast<char>('A'+p.c)<<p.r+1;
}
