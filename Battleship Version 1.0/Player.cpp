/* File:   Player.cpp
 * Author: Xavier McCleod, Created on December 15th, 2026
 * Purpose: Implements Player class */
#include <cstdlib>
#include <cstring>
#include "Player.h"
#include "Exceptions.h"
using namespace std;

int Player::made=0;

/// Returns sentence that describes the result of a shot
string resultText(Result r){
    if(r==MISSED)return "Miss.";
    if(r==HITSHIP)return "Hit!";
    return "A ship was sunk!";
}
/// Creates a player with a name and a standard fleet that is not yet placed
Player::Player(const string &n):name(n){
    made++;
}
/// Does nothing itself, but is virtual so derived players are destroyed correctly
Player::~Player(){
}
/// Places fleet randomly (derived classes may ask the user instead)
void Player::placeFleet(){
    randomFleet();
}
/// Puts every ship on the board at a random free spot
void Player::randomFleet(){
    fleet=Fleet();
    own.clear();
    for(int i=0;i<fleet.size();i++){
        do{
            Orient d=(rand()%2)?HORIZ:VERT;
            fleet[i].place(Coord(rand()%SIZE,rand()%SIZE),d);
        }while(!own.place(fleet[i]));
    }
}
/// Fires at a square of the foe's board, updating both players, and returns the result (INVALID if already fired there)
Result Player::fireAt(Player &foe,const Coord &p){
    Cell t=foe.own.at(p);
    if(t==HIT||t==MISS||t==SANK)return INVALID;
    if(t!=SHIP){
        foe.own.put(p,MISS);
        shots.put(p,MISS);
        return MISSED;
    }
    foe.own.put(p,HIT);
    shots.put(p,HIT);
    Ship *s=foe.fleet.find(p);
    if(s==0)return HITSHIP;
    ++(*s);
    if(!s->sunk())return HITSHIP;
    for(int i=0;i<s->length();i++)shots.put(s->cellAt(i),SANK);
    return SUNK;
}
/// Returns number of shots this player has fired
int Player::shotCount() const {
    return shots.count(HIT)+shots.count(MISS)+shots.count(SANK);
}
/// Returns number of shots that hit a ship
int Player::hitCount() const {
    return shots.count(HIT)+shots.count(SANK);
}
/// Writes name, the fleet and both boards to a binary stream
void Player::write(ostream &out) const {
    PlrRec rec;
    memset(&rec,0,sizeof(rec));
    strncpy(rec.name,name.c_str(),sizeof(rec.name)-1);
    rec.kind=kind();
    out.write(reinterpret_cast<const char *>(&rec),sizeof(rec));
    fleet.write(out);
    own.write(out);
    shots.write(out);
}
/// Reads name, the fleet and both boards from a binary stream, throwing FileError if they are bad
void Player::read(istream &in){
    PlrRec rec;
    in.read(reinterpret_cast<char *>(&rec),sizeof(rec));
    if(!in)throw FileError("Player record is too short.");
    rec.name[sizeof(rec.name)-1]='\0';
    name=rec.name;
    fleet.read(in);
    own.read(in);
    shots.read(in);
}
/// Returns how many players have been created
int Player::created(){
    return made;
}
