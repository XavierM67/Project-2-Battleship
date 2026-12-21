/* File:   BinFile.h
 * Author: Xavier McCleod, Created on December 16th, 2026
 * Purpose: Template class for a binary file of fixed-size records with random access */
#ifndef BINFILE_H
#define BINFILE_H
#include <fstream>
#include <string>
#include <vector>
#include "Exceptions.h"

/// A file that holds an array of records of type T, read and written by record number
template<class T> class BinFile {
    private:
        std::string path;   ///< File name
    public:
        explicit BinFile(const std::string &p):path(p){}
        int count() const;
        T get(int i) const;
        void put(int i,const T &rec);
        std::vector<T> all() const;
};

/// Returns number of whole records in the file (0 if file does not exist)
template<class T> int BinFile<T>::count() const {
    std::ifstream in(path.c_str(),std::ios::binary|std::ios::ate);
    if(!in.is_open())return 0;
    return static_cast<int>(in.tellg()/sizeof(T));
}
/// Reads record number i by seeking to byte i*sizeof(T), throwing FileError on failure
template<class T> T BinFile<T>::get(int i) const {
    std::ifstream in(path.c_str(),std::ios::binary);
    if(!in.is_open())throw FileError("Cannot open "+path);
    T rec;
    in.seekg(static_cast<std::streamoff>(i)*sizeof(T),std::ios::beg);
    in.read(reinterpret_cast<char *>(&rec),sizeof(T));
    if(!in)throw FileError("Cannot read record from "+path);
    return rec;
}
/// Writes record number i in place (or at the end), creating the file if needed
template<class T> void BinFile<T>::put(int i,const T &rec){
    std::fstream io(path.c_str(),std::ios::in|std::ios::out|std::ios::binary);
    if(!io.is_open()){
        std::ofstream make(path.c_str(),std::ios::binary);
        make.close();
        io.clear();
        io.open(path.c_str(),std::ios::in|std::ios::out|std::ios::binary);
        if(!io.is_open())throw FileError("Cannot create "+path);
    }
    io.seekp(static_cast<std::streamoff>(i)*sizeof(T),std::ios::beg);
    io.write(reinterpret_cast<const char *>(&rec),sizeof(T));
    io.close();
    if(io.fail())throw FileError("Cannot write to "+path);
}
/// Reads every record in the file into a vector
template<class T> std::vector<T> BinFile<T>::all() const {
    int n=count();
    std::vector<T> v(n);
    if(n==0)return v;
    std::ifstream in(path.c_str(),std::ios::binary);
    in.read(reinterpret_cast<char *>(&v[0]),static_cast<std::streamsize>(n)*sizeof(T));
    if(!in)throw FileError("Cannot read "+path);
    return v;
}
#endif
