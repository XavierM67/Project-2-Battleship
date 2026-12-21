/* File:   Player.h
 * Author: Xavier McCleod, Created on December 15th, 2026
 * Purpose: Declares Move, PlrRec and Player, the abstract base class of every player */
#ifndef PLAYER_H
#define PLAYER_H
#include <string>
#include <ostream>
#include <istream>
#include "Board.h"
#include "Fleet.h"
#include "Coord.h"
#include "Serializable.h"
#include "Types.h"

/// What a player decided to do on a turn
class Move {
    private:
        Kind  k;   ///< Fire a shot or ask for a menu command
        Coord p;   ///< Target square when firing
    public:
        Move(Kind kd=FIRE,const Coord &pos=Coord()):k(kd),p(pos){}
        Kind kind() const {return k;}
        Coord pos() const {return p;}
};

/// Fixed-size record that holds one player's name and type in the save file
struct PlrRec {
    char name[32];
    int  kind;
};

std::string resultText(Result r);

/// Abstract base class: a name, two boards and a fleet, plus the rules of firing a shot
class Player : public Serializable {
    private:
        static int made;   ///< Number of players created so far
    protected:
        std::string name;   ///< Player's name
        Board own;          ///< Own ships and the shots received
        Board shots;        ///< Shots fired at the enemy
        Fleet fleet;        ///< Own ships (aggregation)
    public:
        explicit Player(const std::string &n);
        virtual ~Player();
        Player(const Player &) = delete;
        Player &operator=(const Player &) = delete;
        const std::string &getName() const {return name;}
        const Board &ownBoard() const {return own;}
        const Board &shotBoard() const {return shots;}
        virtual Move getMove() = 0;
        virtual int kind() const = 0;
        virtual std::string title() const = 0;
        virtual void report(const Coord &p,Result r) const = 0;
        virtual void placeFleet();
        void randomFleet();
        Result fireAt(Player &foe,const Coord &p);
        bool defeated() const {return fleet.allSunk();}
        int shotCount() const;
        int hitCount() const;
        const Fleet &getFleet() const {return fleet;}
        void write(std::ostream &out) const override;
        void read(std::istream &in) override;
        static int created();
};
#endif
