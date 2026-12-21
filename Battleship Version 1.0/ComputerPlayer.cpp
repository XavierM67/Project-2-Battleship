/* File:   ComputerPlayer.cpp
 * Author: Xavier McCleod, Created on December 15th, 2026
 * Purpose: Implements ComputerPlayer class */
#include <cstdlib>
#include <iostream>
#include <vector>
#include "ComputerPlayer.h"
#include "Exceptions.h"
using namespace std;

/// Creates a computer player and places its ships at random
ComputerPlayer::ComputerPlayer(const string &n):Player(n){
}
/// Returns text that describes this kind of player
string ComputerPlayer::title() const {
    return "Computer (Easy)";
}
/// Returns a random square that has not been fired at yet, or throws GameError if there is none
Coord ComputerPlayer::randomCell() const {
    vector<Coord> open;
    for(int r=0;r<SIZE;r++)
        for(int c=0;c<SIZE;c++)
            if(shots.at(Coord(r,c))==EMPTY)open.push_back(Coord(r,c));
    if(open.empty())throw GameError("No squares left to fire at.");
    return open[rand()%open.size()];
}
/// Chooses a random square to fire at
Move ComputerPlayer::getMove(){
    return Move(FIRE,randomCell());
}
/// Prints where the computer fired and what happened
void ComputerPlayer::report(const Coord &p,Result r) const {
    cout<<name<<" fires at "<<p<<": "<<resultText(r)<<"\n";
}
