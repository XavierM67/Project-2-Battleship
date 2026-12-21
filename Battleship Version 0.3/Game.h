/* File:   Game.h
 * Author: Xavier McCleod, Created on December 16th, 2026
 * Purpose: Declares Header and Game, which runs a match between two players */
#ifndef GAME_H
#define GAME_H
#include <string>
#include "Player.h"
#include "Record.h"

// Fixed-size record at the start of a save file
struct Header {
    char magic[8];
    int  ver,size,level;
};

// A match: owns two players (human first) and calls them only through the Player interface
class Game {
    private:
        Player *plr[2];      // plr[0] is the human, plr[1] the computer
        int     level;       // Computer skill, 1 easy or 2 hard
        bool    over;        // True when the match has ended
        RecordFile rf;       // Win/loss records
        static int played;   // Matches finished so far
        Player *build(int kind,const std::string &n) const;
        void finish(int win);
    public:
        Game();
        ~Game();
        Game(const Game &) = delete;
        Game &operator=(const Game &) = delete;
        void setup(const std::string &n,int lvl);
        Player &human() {return *plr[0];}
        const RecordFile &records() const {return rf;}
        void run();
        void save(const char *file) const;
        void load(const char *file);
        void showScores() const;
        static int gamesPlayed();
};

#endif
