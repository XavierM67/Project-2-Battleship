/* File:   Screen.cpp
 * Author: Xavier McCleod, Created on December 15th, 2026
 * Purpose: Implements Screen class */
#include <iostream>
#include "Screen.h"
#include "Player.h"
using namespace std;

/// Prints enemy waters (shots fired) beside the player's own fleet
void Screen::show(const Player &p){
    cout<<"\n  . water  S ship  X hit  o miss  # sunk\n";
    cout<<"\n      ENEMY WATERS                 YOUR FLEET\n   ";
    for(int c=0;c<SIZE;c++)cout<<char('A'+c)<<' ';
    cout<<"      ";
    for(int c=0;c<SIZE;c++)cout<<char('A'+c)<<' ';
    cout<<"\n";
    for(int r=0;r<SIZE;r++){
        cout<<(r+1<10?" ":"")<<r+1<<" ";
        for(int c=0;c<SIZE;c++)cout<<p.shotBoard().symbol(r,c)<<' ';
        cout<<"    "<<(r+1<10?" ":"")<<r+1<<" ";
        for(int c=0;c<SIZE;c++)cout<<p.ownBoard().symbol(r,c)<<' ';
        cout<<"\n";
    }
    cout<<"\n";
}
