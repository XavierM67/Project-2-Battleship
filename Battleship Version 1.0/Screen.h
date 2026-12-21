/* File:   Screen.h
 * Author: Xavier McCleod, Created on December 15th, 2026
 * Purpose: Declares Screen, which draws the boards */
#ifndef SCREEN_H
#define SCREEN_H

class Player;

/// Draws a player's two boards side by side (only static functions, so no object is needed)
class Screen {
    public:
        static void show(const Player &p);
};
#endif
