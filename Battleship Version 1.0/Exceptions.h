/* File:   Exceptions.h
 * Author: Xavier McCleod, Created on December 14th, 2026
 * Purpose: Exception classes thrown by the game (all derive from GameError) */
#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H
#include <stdexcept>
#include <string>

/// Base class of every error the game throws on purpose
class GameError : public std::runtime_error {
    public:
        explicit GameError(const std::string &m):std::runtime_error(m){}
};
/// Thrown when typed text cannot be understood
class InputError : public GameError {
    public:
        explicit InputError(const std::string &m):GameError(m){}
};
/// Thrown when a file cannot be opened, read, written or trusted
class FileError : public GameError {
    public:
        explicit FileError(const std::string &m):GameError(m){}
};
/// Thrown when input stream ends (end of file) while the game waits for a line
class EndOfInput : public GameError {
    public:
        EndOfInput():GameError("Input ended."){}
};
#endif
