/* File:   Input.cpp
 * Author: Xavier McCleod, Created on December 14th, 2026
 * Purpose: Implements keyboard input helper */
#include <iostream>
#include "Input.h"
#include "Exceptions.h"
using namespace std;

/// Prints prompt and returns the next line typed, or throws EndOfInput when there is no more input
string readLine(const string &prompt){
    string s;
    cout<<prompt;
    if(!getline(cin,s))throw EndOfInput();
    if(!s.empty()&&s[s.size()-1]=='\r')s.erase(s.size()-1);
    return s;
}
