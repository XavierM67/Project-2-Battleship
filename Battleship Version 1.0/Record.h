/* File:   Record.h
 * Author: Xavier McCleod, Created on December 16th, 2026
 * Purpose: Declares Record (one scoreboard entry) and RecordFile (the file of records) */
#ifndef RECORD_H
#define RECORD_H
#include <string>
#include <vector>
#include "BinFile.h"

/// One player's wins and losses, stored as a fixed-size record
class Record {
    private:
        char nm[16];   ///< Name as a C-string
        int  wins;     ///< Games won
        int  losses;   ///< Games lost
        int  best;     ///< Fewest shots needed for a win (0 if none yet)
    public:
        Record();
        explicit Record(const std::string &n);
        const char *name() const {return nm;}
        int getWins() const {return wins;}
        int getLosses() const {return losses;}
        int getBest() const {return best;}
        void addWin(int shots);
        void addLoss() {losses++;}
        void fix() {nm[sizeof(nm)-1]='\0';}
        bool operator<(const Record &o) const;
        bool operator==(const Record &o) const;
};

/// The records file: finds, updates and lists records using random access
class RecordFile {
    private:
        BinFile<Record> bf;   ///< Generic binary file of Record objects
        int indexOf(const Record &key) const;
    public:
        explicit RecordFile(const std::string &p);
        bool find(const std::string &n,Record &out) const;
        void update(const std::string &n,bool won,int shots);
        std::vector<Record> top(size_t k) const;
};
#endif
