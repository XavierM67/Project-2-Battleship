/* File:   HuntingComputer.h
 * Author: Xavier McCleod, Created on December 15th, 2026
 * Purpose: Declares HuntingComputer, the hard computer opponent that hunts and finishes ships */
#ifndef HUNTINGCOMPUTER_H
#define HUNTINGCOMPUTER_H
#include "ComputerPlayer.h"

// A computer opponent that follows up on hits (hard level), built on ComputerPlayer
class HuntingComputer : public ComputerPlayer {
    private:
        bool lineHit(const Coord &h,Coord &p) const;
        bool nearHit(const Coord &h,Coord &p) const;
        Coord huntCell() const;
    public:
        explicit HuntingComputer(const std::string &n="Computer");
        Move getMove() override;
        int kind() const override {return 2;}
        std::string title() const override;
};

#endif
