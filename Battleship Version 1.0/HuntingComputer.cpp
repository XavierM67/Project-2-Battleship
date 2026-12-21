/* File:   HuntingComputer.cpp
 * Author: Xavier McCleod, Created on December 15th, 2026
 * Purpose: Implements HuntingComputer class */
#include <cstdlib>
#include <vector>
#include "HuntingComputer.h"
using namespace std;

/// Creates a hunting computer player
HuntingComputer::HuntingComputer(const string &n):ComputerPlayer(n){
}
/// Returns text that describes this kind of player
string HuntingComputer::title() const {
    return "Computer (Hard)";
}
/// Looks for two hits in a row through h and returns the empty square at the end of that line
bool HuntingComputer::lineHit(const Coord &h,Coord &p) const {
    for(int d=0;d<4;d++){
        Coord next=h.step(d),back=h.step(d^1);
        if(next.inBounds()&&back.inBounds()&&shots.at(next)==EMPTY&&shots.at(back)==HIT){
            p=next;
            return true;
        }
    }
    return false;
}
/// Returns an empty square directly above, below, left or right of the hit h
bool HuntingComputer::nearHit(const Coord &h,Coord &p) const {
    for(int d=0;d<4;d++){
        Coord next=h.step(d);
        if(next.inBounds()&&shots.at(next)==EMPTY){
            p=next;
            return true;
        }
    }
    return false;
}
/// Picks a random empty square on the checkerboard pattern (row+column even), or any empty square if none are left
Coord HuntingComputer::huntCell() const {
    vector<Coord> pick;
    for(int r=0;r<SIZE;r++)
        for(int c=0;c<SIZE;c++)
            if((r+c)%2==0&&shots.at(Coord(r,c))==EMPTY)pick.push_back(Coord(r,c));
    if(pick.empty())return randomCell();
    return pick[rand()%pick.size()];
}
/// Finishes off any ship it has hit, and otherwise takes a hunting shot
Move HuntingComputer::getMove(){
    for(int r=0;r<SIZE;r++){
        for(int c=0;c<SIZE;c++){
            Coord h(r,c),p;
            if(shots.at(h)!=HIT)continue;
            if(lineHit(h,p)||nearHit(h,p))return Move(FIRE,p);
        }
    }
    return Move(FIRE,huntCell());
}
