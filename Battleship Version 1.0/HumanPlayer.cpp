/* File:   HumanPlayer.cpp
 * Author: Xavier McCleod, Created on December 15th, 2026
 * Purpose: Implements HumanPlayer class */
#include <iostream>
#include "HumanPlayer.h"
#include "Screen.h"
#include "Input.h"
#include "Utils.h"
#include "Exceptions.h"
using namespace std;

/// Creates a human player with a name
HumanPlayer::HumanPlayer(const string &n):Player(n){
}
/// Returns text that describes this kind of player
string HumanPlayer::title() const {
    return "Human";
}
/// Asks until the user types a new square to fire at or a menu command (S, L, H or Q)
Move HumanPlayer::getMove(){
    for(;;){
        string s=readLine("Fire at (e.g. B7, or S=save L=load H=scores R=recap F=foe fleet Q=quit): ");
        if(s.size()==1){
            switch(upper(s[0])){
                case 'S':return Move(SAVEG);
                case 'L':return Move(LOADG);
                case 'H':return Move(SCORES);
                case 'R':return Move(RECAP);
                case 'F':return Move(FLEET);
                case 'Q':return Move(QUIT);
            }
            cout<<"  Invalid coordinate.\n";
            continue;
        }
        try{
            Coord p=Coord::fromText(s);
            if(shots.at(p)!=EMPTY)cout<<"  Already fired there.\n";
            else return Move(FIRE,p);
        }catch(const InputError &e){
            cout<<"  "<<e.what()<<"\n";
        }
    }
}
/// Prints result of the human's own shot
void HumanPlayer::report(const Coord &p,Result r) const {
    (void)p;
    cout<<"  "<<resultText(r)<<"\n";
}
/// Lets the user place each ship by typing a start square and H or V (for example B3 H)
void HumanPlayer::placeFleet(){
    fleet=Fleet();
    own.clear();
    for(int i=0;i<fleet.size();i++){
        Ship &s=fleet[i];
        bool ok=false;
        while(!ok){
            Screen::show(*this);
            string t=readLine("Place the "+string(s.name())+" ("+to_string(s.length())
                              +" long) - start and H/V (e.g. B3 H): ");
            size_t sp=t.find(' ');
            try{
                if(sp==string::npos||t.size()!=sp+2)throw InputError("bad");
                Coord p=Coord::fromText(t.substr(0,sp));
                char d=upper(t[sp+1]);
                if(d!='H'&&d!='V')throw InputError("bad");
                s.place(p,d=='H'?HORIZ:VERT);
                ok=own.place(s);
                if(!ok)cout<<"  Off the board or overlapping.\n";
            }catch(const InputError &){
                cout<<"  Format is like B3 H.\n";
            }
        }
    }
}
