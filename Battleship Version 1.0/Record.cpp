/* File:   Record.cpp
 * Author: Xavier McCleod, Created on December 16th, 2026
 * Purpose: Implements Record and RecordFile classes */
#include <algorithm>
#include <cstring>
#include "Record.h"
using namespace std;

/// Creates an empty record with no name
Record::Record():wins(0),losses(0),best(0){
    memset(nm,0,sizeof(nm));
}
/// Creates a record for a player (only the first 15 characters of the name are kept)
Record::Record(const string &n):wins(0),losses(0),best(0){
    memset(nm,0,sizeof(nm));
    strncpy(nm,n.c_str(),sizeof(nm)-1);
}
/// Adds a win and keeps the smallest number of shots a win has taken
void Record::addWin(int shots){
    wins++;
    if(best==0||shots<best)best=shots;
}
/// Orders records so that more wins come first, then fewer losses, then name
bool Record::operator<(const Record &o) const {
    if(wins!=o.wins)return wins>o.wins;
    if(losses!=o.losses)return losses<o.losses;
    return strcmp(nm,o.nm)<0;
}
/// Returns true if both records belong to the same player
bool Record::operator==(const Record &o) const {
    return strcmp(nm,o.nm)==0;
}
/// Creates an object for the records file with the given name
RecordFile::RecordFile(const string &p):bf(p){
}
/// Returns record number of a player, or -1 if player has none
int RecordFile::indexOf(const Record &key) const {
    int n=bf.count();
    for(int i=0;i<n;i++){
        Record r=bf.get(i);
        r.fix();
        if(r==key)return i;
    }
    return -1;
}
/// Copies a player's record into out and returns true, or returns false if player has none
bool RecordFile::find(const string &n,Record &out) const {
    try{
        int i=indexOf(Record(n));
        if(i<0)return false;
        out=bf.get(i);
        out.fix();
        return true;
    }catch(const FileError &){
        return false;
    }
}
/// Adds a win (with the shots it took) or a loss to a player's record, reading it and writing it back in place
void RecordFile::update(const string &n,bool won,int shots){
    Record key(n),r=key;
    int i=indexOf(key);
    if(i>=0){
        r=bf.get(i);
        r.fix();
    }else i=bf.count();
    if(won)r.addWin(shots);
    else   r.addLoss();
    bf.put(i,r);
}
/// Returns up to k records, best players first
vector<Record> RecordFile::top(size_t k) const {
    vector<Record> v=bf.all();
    for(size_t i=0;i<v.size();i++)v[i].fix();
    sort(v.begin(),v.end());
    if(v.size()>k)v.resize(k);
    return v;
}
