/* File:   Types.h
 * Author: Xavier McCleod, Created on December 14th, 2026
 * Purpose: Global constants and enumerations shared by every class */
#ifndef TYPES_H
#define TYPES_H

const int  SIZE=10;                    ///< Width and height of each board
const int  NSHIP=5;                    ///< Number of ships in a fleet
const char SAVE[]="battleship2.sav";   ///< Save game file name
const char RECF[]="records2.dat";      ///< Win/loss records file name

enum Cell   {EMPTY,SHIP,HIT,MISS,SANK};                   ///< What a board square holds
enum Orient {HORIZ,VERT};                                 ///< Direction a ship points
enum Result {INVALID=-1,MISSED,HITSHIP,SUNK};             ///< Outcome of a shot
enum Kind   {FIRE,SAVEG,LOADG,SCORES,RECAP,FLEET,QUIT};   ///< What the human asked for
#endif
