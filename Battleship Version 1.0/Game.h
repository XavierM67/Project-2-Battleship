/* File:   Game.h
 * Author: Xavier McCleod, Created on December 16th, 2026
 * Purpose: Declares Header and Game, which runs a match between two players */
#ifndef GAME_H
#define GAME_H
#include <deque>
#include <string>
#include "Player.h"
#include "Record.h"

/// Fixed-size record at the start of a save file
struct Header {
    char magic[8];
    int  ver,size,level;
};

/// A match: owns two players (human first) and calls them only through the Player interface
class Game {
    private:
        Player *plr[2];                ///< plr[0] is the human, plr[1] the computer
        int     level;                 ///< Computer skill, 1 easy or 2 hard
        bool    over;                  ///< True when the match has ended
        int     win;                   ///< Index of the winner, or -1 if nobody won
        std::deque<std::string> log;   ///< The last few shots, for the recap
        RecordFile rf;                 ///< Win/loss records
        static int played;             ///< Matches finished so far
        Player *build(int kind,const std::string &n) const;
        void finish(int w);
        void note(int who,const Coord &p,Result r);
        void recap() const;
        void foes(int who) const;
        void summary() const;
    public:
        Game();
        ~Game();
        Game(const Game &) = delete;
        Game &operator=(const Game &) = delete;
        void setup(const std::string &n,int lvl);
        Player &human() {return *plr[0];}
        const RecordFile &records() const {return rf;}
        int winner() const {return win;}
        bool quit() const {return over&&win<0;}
        void run();
        void save(const char *file) const;
        void load(const char *file);
        void showScores() const;
        static int gamesPlayed();
};
#endif
