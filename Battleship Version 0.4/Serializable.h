/* File:   Serializable.h
 * Author: Xavier McCleod, Created on December 17th, 2026
 * Purpose: Declares Serializable, an abstract interface for objects saved to a binary stream */
#ifndef SERIALIZABLE_H
#define SERIALIZABLE_H
#include <istream>
#include <ostream>

// Interface (abstract class with only pure virtual functions) for anything stored in the save file
class Serializable {
    public:
        virtual ~Serializable(){}
        virtual void write(std::ostream &out) const = 0;
        virtual void read(std::istream &in) = 0;
};

#endif
