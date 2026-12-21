/* File:   Ship.cpp
 * Author: Xavier McCleod, Created on December 14th, 2026
 * Purpose: Implements Ship class */
#include <cstring>
#include "Ship.h"
#include "Exceptions.h"
using namespace std;

int Ship::live=0;

/// Creates an unnamed ship of length 0
Ship::Ship():len(0),hits(0),start(0,0),dir(HORIZ){
    nm[0]='\0';
    live++;
}
/// Creates a ship with a name and a length
Ship::Ship(const char *n,int l):len(l),hits(0),start(0,0),dir(HORIZ){
    strncpy(nm,n,sizeof(nm)-1);
    nm[sizeof(nm)-1]='\0';
    live++;
}
/// Copies another ship
Ship::Ship(const Ship &o):len(o.len),hits(o.hits),start(o.start),dir(o.dir){
    strcpy(nm,o.nm);
    live++;
}
/// Assigns another ship's name, length, damage and position to this one
Ship &Ship::operator=(const Ship &o){
    if(this!=&o){
        strcpy(nm,o.nm);
        len=o.len;
        hits=o.hits;
        start=o.start;
        dir=o.dir;
    }
    return *this;
}
/// Removes ship from the count of live ships
Ship::~Ship(){
    live--;
}
/// Sets first square and direction
void Ship::place(const Coord &p,Orient d){
    start=p;
    dir=d;
}
/// Returns the square that is covered by the i-th part of the ship
Coord Ship::cellAt(int i) const {
    return start+Coord(dir==VERT?i:0,dir==HORIZ?i:0);
}
/// Returns true if any part of the ship is on the square
bool Ship::covers(const Coord &p) const {
    for(int i=0;i<len;i++)
        if(cellAt(i)==p)return true;
    return false;
}
/// Records one more hit on the ship (never more than its length)
Ship &Ship::operator++(){
    if(hits<len)hits++;
    return *this;
}
/// Writes ship as one fixed-size record
void Ship::write(ostream &out) const {
    ShipRec rec;
    memset(&rec,0,sizeof(rec));
    strcpy(rec.name,nm);
    rec.len=len;
    rec.hits=hits;
    rec.row=start.row();
    rec.col=start.col();
    rec.dir=dir;
    out.write(reinterpret_cast<const char *>(&rec),sizeof(rec));
}
/// Reads one ship record, throwing FileError if the values make no sense
void Ship::read(istream &in){
    ShipRec rec;
    in.read(reinterpret_cast<char *>(&rec),sizeof(rec));
    if(!in)throw FileError("Ship record is too short.");
    rec.name[sizeof(rec.name)-1]='\0';
    if(rec.len<1||rec.len>SIZE||rec.hits<0||rec.hits>rec.len||rec.dir<0||rec.dir>1)
        throw FileError("Ship record is corrupt.");
    Ship tmp(rec.name,rec.len);
    tmp.hits=rec.hits;
    tmp.place(Coord(rec.row,rec.col),static_cast<Orient>(rec.dir));
    if(!tmp.cellAt(0).inBounds()||!tmp.cellAt(rec.len-1).inBounds())
        throw FileError("Ship is off the board.");
    *this=tmp;
}
/// Returns how many Ship objects exist right now
int Ship::alive(){
    return live;
}
/// Prints a ship as its name and length, such as Cruiser (3)
ostream &operator<<(ostream &out,const Ship &s){
    return out<<s.nm<<" ("<<s.len<<")";
}
