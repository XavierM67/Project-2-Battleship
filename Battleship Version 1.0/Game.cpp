/* File:   Game.cpp
 * Author: Xavier McCleod, Created on December 16th, 2026
 * Purpose: Implements Game class */
#include <iostream>
#include <iomanip>
#include <cstring>
#include <sstream>
#include "Game.h"
#include "HumanPlayer.h"
#include "HuntingComputer.h"
#include "Screen.h"
#include "Utils.h"
using namespace std;

int Game::played=0;

/// Creates a match with no players yet
Game::Game():level(1),over(false),win(-1),rf(RECF){
    plr[0]=plr[1]=0;
}
/// Deletes both players through their base class pointers (their destructors are virtual)
Game::~Game(){
    delete plr[0];
    delete plr[1];
}
/// Returns a new human (kind 0), easy computer (kind 1) or hard computer (kind 2)
Player *Game::build(int kind,const string &n) const {
    if(kind==0)return new HumanPlayer(n);
    if(kind==1)return new ComputerPlayer("Computer");
    return new HuntingComputer("Computer");
}
/// Creates two players, using lvl for the computer's skill, and places the computer's ships
void Game::setup(const string &n,int lvl){
    delete plr[0];
    delete plr[1];
    level=clampTo(lvl,1,2);
    plr[0]=build(0,n);
    plr[1]=build(level,"Computer");
    plr[1]->placeFleet();
    over=false;
    win=-1;
    log.clear();
}
/// Plays the match, asking each player for a move through the Player pointers until someone wins or the human quits
void Game::run(){
    if(plr[0]==0||plr[1]==0)throw logic_error("Game::setup was not called");
    int cur=0;
    while(!over){
        if(cur==0)Screen::show(*plr[0]);
        Move m=plr[cur]->getMove();
        switch(m.kind()){
            case FIRE:{
                Result r=plr[cur]->fireAt(*plr[1-cur],m.pos());
                plr[cur]->report(m.pos(),r);
                note(cur,m.pos(),r);
                if(plr[1-cur]->defeated())finish(cur);
                else cur=1-cur;
                break;
            }
            case SAVEG:
                try{
                    save(SAVE);
                    cout<<"  Game saved.\n";
                }catch(const FileError &){
                    cout<<"  Save failed.\n";
                }
                break;
            case LOADG:
                try{
                    load(SAVE);
                    cout<<"  Game loaded.\n";
                    Screen::show(*plr[0]);
                }catch(const FileError &){
                    cout<<"  No valid save file.\n";
                }
                break;
            case SCORES:
                showScores();
                break;
            case RECAP:
                recap();
                break;
            case FLEET:
                foes(cur);
                break;
            case QUIT:
                over=true;
        }
    }
}
/// Announces winner (0 human, 1 computer), updates the records file and shows the summary and the scoreboard
void Game::finish(int w){
    if(w==1)Screen::show(*plr[0]);
    cout<<"\n*** "<<plr[w]->getName()<<" wins! ***\n";
    summary();
    try{
        rf.update(plr[w]->getName(),true,plr[w]->shotCount());
        rf.update(plr[1-w]->getName(),false,plr[1-w]->shotCount());
    }catch(const FileError &){
        cout<<"  (Could not update the records file.)\n";
    }
    showScores();
    over=true;
    win=w;
    played++;
}
/// Adds one shot to the recap log, keeping only the last eight
void Game::note(int who,const Coord &p,Result r){
    ostringstream o;
    o<<(who==0?string("You"):plr[who]->getName())<<" fired at "<<p<<": "<<resultText(r);
    log.push_back(o.str());
    if(log.size()>8)log.pop_front();
}
/// Prints last few shots of both players
void Game::recap() const {
    if(log.empty()){
        cout<<"  Nothing has been fired yet.\n";
        return;
    }
    cout<<"\n  ------ LAST SHOTS ------\n";
    for(size_t i=0;i<log.size();i++)cout<<"  "<<i+1<<". "<<log[i]<<"\n";
    cout<<"\n";
}
/// Prints opponent's ships that are still afloat and how many of its squares have been hit
void Game::foes(int who) const {
    const Player &foe=*plr[1-who];
    int left=foe.getFleet().afloat();
    cout<<"  Enemy ships afloat ("<<left<<" of "<<NSHIP<<"): "<<foe.getFleet()<<"\n";
    cout<<"  Your hits so far: "<<plr[who]->hitCount()<<" of "<<plr[who]->shotCount()<<" shots\n";
}
/// Prints each player's shots, hits, accuracy and the ships still afloat
void Game::summary() const {
    cout<<"\n  Game summary\n  "<<left<<setw(12)<<"Name"<<right<<setw(7)<<"Shots"<<setw(6)<<"Hits"
        <<setw(10)<<"Accuracy"<<"  Ships afloat\n";
    for(int i=0;i<2;i++){
        int n=plr[i]->shotCount(),h=plr[i]->hitCount();
        cout<<"  "<<left<<setw(12)<<plr[i]->getName()<<right<<setw(7)<<n<<setw(6)<<h
            <<setw(9)<<(n==0?0:h*100/n)<<"%  "<<plr[i]->getFleet()<<"\n";
    }
}
/// Writes whole match to a binary file, throwing FileError if it cannot be written
void Game::save(const char *file) const {
    ofstream out(file,ios::binary);
    if(!out.is_open())throw FileError("Cannot create the save file.");
    Header h;
    memset(&h,0,sizeof(h));
    strcpy(h.magic,"BSHIPS2");
    h.ver=2;
    h.size=SIZE;
    h.level=level;
    out.write(reinterpret_cast<const char *>(&h),sizeof(h));
    plr[0]->write(out);
    plr[1]->write(out);
    out.close();
    if(out.fail())throw FileError("Cannot write the save file.");
}
/// Loads a match from a binary file. Throws FileError, and leaves the current match alone, if file is missing or not a valid save
void Game::load(const char *file){
    ifstream in(file,ios::binary);
    if(!in.is_open())throw FileError("No save file.");
    in.seekg(0,ios::end);
    long sz=static_cast<long>(in.tellg());
    in.seekg(0,ios::beg);
    long want=sizeof(Header)+2*(sizeof(PlrRec)+NSHIP*sizeof(ShipRec)+2*SIZE*SIZE*sizeof(int));
    if(sz!=want)throw FileError("Save file has the wrong size.");
    Header h;
    in.read(reinterpret_cast<char *>(&h),sizeof(h));
    h.magic[sizeof(h.magic)-1]='\0';
    if(!in||strcmp(h.magic,"BSHIPS2")!=0||h.ver!=2||h.size!=SIZE||h.level<1||h.level>2)
        throw FileError("Save file header is not valid.");
    Player *a=build(0,""),*b=0;
    try{
        b=build(h.level,"");
        a->read(in);
        b->read(in);
    }catch(...){
        delete a;
        delete b;
        throw;
    }
    delete plr[0];
    delete plr[1];
    plr[0]=a;
    plr[1]=b;
    level=h.level;
    over=false;
    win=-1;
    log.clear();
}
/// Prints top ten records, sorted with the most wins first
void Game::showScores() const {
    vector<Record> top=rf.top(10);
    if(top.empty()){
        cout<<"  No records yet.\n";
        return;
    }
    int w=4;
    for(size_t i=0;i<top.size();i++)w=maxOf(w,static_cast<int>(strlen(top[i].name())));
    cout<<"\n  ------ SCOREBOARD ------\n";
    cout<<"  "<<left<<setw(w+2)<<"Name"<<right<<setw(6)<<"Wins"<<setw(8)<<"Losses"<<setw(6)<<"Best"<<"\n";
    for(size_t i=0;i<top.size();i++)
        cout<<"  "<<left<<setw(w+2)<<top[i].name()<<right<<setw(6)<<top[i].getWins()
            <<setw(8)<<top[i].getLosses()<<setw(6)<<top[i].getBest()<<"\n";
    cout<<"\n";
}
/// Returns how many matches have been finished
int Game::gamesPlayed(){
    return played;
}
