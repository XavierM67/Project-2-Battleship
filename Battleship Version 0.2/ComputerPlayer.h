/* File:   ComputerPlayer.h
 * Author: Xavier McCleod, Created on December 15th, 2026
 * Purpose: Declares ComputerPlayer, the easy computer opponent that fires at random */
#ifndef COMPUTERPLAYER_H
#define COMPUTERPLAYER_H
#include "Player.h"

// A computer opponent that fires at a random square it has not tried (easy level)
class ComputerPlayer : public Player {
    protected:
        Coord randomCell() const;
    public:
        explicit ComputerPlayer(const std::string &n="Computer");
        Move getMove() override;
        int kind() const override {return 1;}
        std::string title() const override;
        void report(const Coord &p,Result r) const override;
};

#endif
