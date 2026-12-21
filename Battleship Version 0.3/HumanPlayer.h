/* File:   HumanPlayer.h
 * Author: Xavier McCleod, Created on December 15th, 2026
 * Purpose: Declares HumanPlayer, a player controlled from the keyboard */
#ifndef HUMANPLAYER_H
#define HUMANPLAYER_H
#include "Player.h"

// A player that reads its shots, menu commands and ship placement from the keyboard
class HumanPlayer : public Player {
    public:
        explicit HumanPlayer(const std::string &n);
        Move getMove() override;
        int kind() const override {return 0;}
        std::string title() const override;
        void report(const Coord &p,Result r) const override;
        void placeFleet() override;
};

#endif
