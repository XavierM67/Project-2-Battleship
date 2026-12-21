/* File:   Utils.h
 * Author: Xavier McCleod, Created on December 14th, 2026
 * Purpose: Small generic function templates and inline helpers */
#ifndef UTILS_H
#define UTILS_H
#include <cctype>

/// Returns v limited to the range lo..hi
template<class T> T clampTo(T v,T lo,T hi){
    return v<lo?lo:(v>hi?hi:v);
}
/// Returns the larger of two values of any type that supports the < operator
template<class T> const T &maxOf(const T &a,const T &b){
    return a<b?b:a;
}
/// Returns upper case version of a character
inline char upper(char c){
    return static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
}
#endif
