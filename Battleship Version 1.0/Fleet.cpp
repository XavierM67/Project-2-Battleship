/* File:   Fleet.cpp
 * Author: Xavier McCleod, Created on December 14th, 2026
 * Purpose: Implements Fleet class */
#include <stdexcept>
#include "Fleet.h"
using namespace std;

static const char *NAMES[NSHIP]={"Carrier","Battleship","Cruiser","Submarine","Destroyer"};
static const int   LENS[NSHIP]={5,4,3,3,2};

/// Creates a standard fleet of five ships
Fleet::Fleet(){
    for(int i=0;i<NSHIP;i++)ships[i]=Ship(NAMES[i],LENS[i]);
}
/// Returns ship i, throwing out_of_range if i is not 0 to 4
Ship &Fleet::operator[](int i){
    if(i<0||i>=NSHIP)throw out_of_range("Fleet index out of range");
    return ships[i];
}
/// Returns a read only reference to ship i, throwing out_of_range if i is not 0 to 4
const Ship &Fleet::operator[](int i) const {
    if(i<0||i>=NSHIP)throw out_of_range("Fleet index out of range");
    return ships[i];
}
/// Returns a pointer to the ship on a square, or NULL if there is none
Ship *Fleet::find(const Coord &p){
    for(Ship *s=ships;s<ships+NSHIP;s++)
        if(s->covers(p))return s;
    return 0;
}
/// Returns true if every ship has been sunk
bool Fleet::allSunk() const {
    return afloat()==0;
}
/// Returns number of ships that are still afloat
int Fleet::afloat() const {
    int n=0;
    for(int i=0;i<NSHIP;i++)if(!ships[i].sunk())n++;
    return n;
}
/// Prints ships that are still afloat, such as Carrier (5), Cruiser (3), or none
ostream &operator<<(ostream &out,const Fleet &f){
    bool any=false;
    for(int i=0;i<NSHIP;i++){
        if(f.ships[i].sunk())continue;
        out<<(any?", ":"")<<f.ships[i];
        any=true;
    }
    if(!any)out<<"none";
    return out;
}
/// Writes all ships to a binary stream
void Fleet::write(ostream &out) const {
    for(int i=0;i<NSHIP;i++)ships[i].write(out);
}
/// Reads all ships from a binary stream
void Fleet::read(istream &in){
    for(int i=0;i<NSHIP;i++)ships[i].read(in);
}
