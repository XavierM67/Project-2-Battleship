/* 
 * File:   main.cpp
 * Author: Xavier McCleod
 * Created on December 16th, 2026
 * Purpose:  Project 2: Battleship (object-oriented)
 *           Final Iteration: The program flow stays in main.cpp, while every class is split into a
 *           header (specification) and a source file (implementation)
 */

//System Libraries
#include <iostream>  //I/O Library
#include <cstdlib>   //rand, srand
#include <ctime>     //time for random seed
#include <iomanip>   //setprecision
using namespace std;

//User Libraries
#include "Game.h"
#include "Input.h"
#include "Utils.h"
#include "Tally.h"
#include "Exceptions.h"

//Global Constants Only, No Global Variables

//Function Prototypes
int  askLevel();
bool askYes(const string &q);
void placeShips(Game &g);

//Execution of Code Begins Here
int main(int argc, char** argv) {
    //Set the random number seed here
    srand(static_cast<unsigned int>(time(0)));
    
    //Declare all variables for this function
    string name;                         //The input player's name
    Game   g;                            //The match
    Record rec;                          //Human's saved win/loss record
    Tally<int> won;                      //Shots the human needed in each game won this session
    int    games=0;                      //Games started this session
    bool   again=true;                   //Play another game flag
    
    try{
        //Initialize all known variables
        name=readLine("Enter your name: ");
        if(name.empty())name="Admiral";
        
        //Process Inputs to Outputs -> Mapping Process
        while(again){
            g.setup(name,askLevel());
            games++;
            if(g.records().find(name,rec))
                cout<<"Welcome back, "<<name<<"!  Record: "<<rec.getWins()<<"W-"<<rec.getLosses()<<"L\n";
            else cout<<"Welcome, "<<name<<"!\n";
            placeShips(g);
            g.run();
            if(g.winner()==0)won+=g.human().shotCount();
            again=!g.quit()&&askYes("Play again? (Y/N) ");
        }
    }catch(const EndOfInput &){
        cout<<"\n";
    }catch(const exception &e){
        cerr<<"Error: "<<e.what()<<"\n";
        return 1;
    }
    
    //Display the Inputs/Outputs
    cout<<"\nThis session: "<<games<<" game(s) started, "<<Game::gamesPlayed()<<" finished, "
        <<name<<" won "<<won.count();
    if(won.count()>0)
        cout<<" (fewest shots "<<won.smallest()<<", average "<<fixed<<setprecision(1)<<won.mean()<<")";
    cout<<".\n";
    
    //Exit stage right
    return 0;
}

//Asks which computer opponent to play against and returns 1 (easy) or 2 (hard)
int askLevel(){
    for(;;){
        string s=readLine("Computer skill - (E)asy or (H)ard? ");
        char c=s.empty()?' ':upper(s[0]);
        if(c=='E')return 1;
        if(c=='H')return 2;
        cout<<"  Please enter E or H.\n";
    }
}

//Asks a yes or no question until the answer starts with Y or N, and returns true for yes
bool askYes(const string &q){
    for(;;){
        string s=readLine(q);
        char c=s.empty()?' ':upper(s[0]);
        if(c=='Y')return true;
        if(c=='N')return false;
        cout<<"  Please enter Y or N.\n";
    }
}

//Player chooses whether to place their ships manually or randomly, or by loading a saved game
void placeShips(Game &g){
    bool done=false;
    while(!done){
        string s=readLine("Place ships (M)anually, (R)andomly, or (L)oad a saved game? ");
        switch(s.empty()?' ':upper(s[0])){
            case 'M':g.human().placeFleet();done=true;break;
            case 'R':g.human().randomFleet();done=true;break;
            case 'L':try{
                         g.load(SAVE);
                         done=true;
                     }catch(const FileError &){
                         cout<<"  No valid save file.\n";
                     }
                     break;
            default: cout<<"  Please enter M, R, or L.\n";
        }
    }
}
