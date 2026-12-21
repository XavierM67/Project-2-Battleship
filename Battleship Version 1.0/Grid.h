/* File:   Grid.h
 * Author: Xavier McCleod, Created on December 14th, 2026
 * Purpose: Template class for a two-dimensional dynamic array of any type */
#ifndef GRID_H
#define GRID_H
#include <stdexcept>
#include <istream>
#include <ostream>

/// Two-dimensional array of T allocated on the heap, with deep copying
template<class T> class Grid {
    private:
        T  **cell;   ///< Array of row pointers
        int  rows;   ///< Number of rows
        int  cols;   ///< Number of columns
        void build(int r,int c);
        void release();
    public:
        Grid(int r=1,int c=1,const T &v=T());
        Grid(const Grid &o);
        Grid &operator=(const Grid &o);
        ~Grid();
        T &operator()(int r,int c);
        const T &operator()(int r,int c) const;
        int numRows() const {return rows;}
        int numCols() const {return cols;}
        void fill(const T &v);
        int count(const T &v) const;
        void write(std::ostream &out) const;
        void read(std::istream &in);
};

/// Allocates rows, one array at a time, and records the size
template<class T> void Grid<T>::build(int r,int c){
    rows=r;
    cols=c;
    cell=new T*[rows];
    for(int i=0;i<rows;i++)cell[i]=new T[cols];
}
/// Frees every row and then the array of row pointers
template<class T> void Grid<T>::release(){
    for(int i=0;i<rows;i++)delete []cell[i];
    delete []cell;
    cell=0;
    rows=cols=0;
}
/// Creates a grid of r by c elements that all start as v
template<class T> Grid<T>::Grid(int r,int c,const T &v){
    build(r,c);
    fill(v);
}
/// Creates a deep copy of another grid
template<class T> Grid<T>::Grid(const Grid &o){
    build(o.rows,o.cols);
    for(int i=0;i<rows;i++)
        for(int j=0;j<cols;j++)cell[i][j]=o.cell[i][j];
}
/// Replaces this grid's contents with a deep copy of another grid
template<class T> Grid<T> &Grid<T>::operator=(const Grid &o){
    if(this==&o)return *this;
    release();
    build(o.rows,o.cols);
    for(int i=0;i<rows;i++)
        for(int j=0;j<cols;j++)cell[i][j]=o.cell[i][j];
    return *this;
}
/// Frees all grid's memory
template<class T> Grid<T>::~Grid(){
    release();
}
/// Returns a reference to an element, throwing out_of_range for a bad index
template<class T> T &Grid<T>::operator()(int r,int c){
    if(r<0||r>=rows||c<0||c>=cols)throw std::out_of_range("Grid index out of range");
    return cell[r][c];
}
/// Returns a read only reference to an element, throwing out_of_range for a bad index
template<class T> const T &Grid<T>::operator()(int r,int c) const {
    if(r<0||r>=rows||c<0||c>=cols)throw std::out_of_range("Grid index out of range");
    return cell[r][c];
}
/// Sets every element to v
template<class T> void Grid<T>::fill(const T &v){
    for(int i=0;i<rows;i++)
        for(int j=0;j<cols;j++)cell[i][j]=v;
}
/// Returns how many elements are equal to v
template<class T> int Grid<T>::count(const T &v) const {
    int n=0;
    for(int i=0;i<rows;i++)
        for(int j=0;j<cols;j++)if(cell[i][j]==v)n++;
    return n;
}
/// Writes grid to a binary stream, one row at a time
template<class T> void Grid<T>::write(std::ostream &out) const {
    for(int i=0;i<rows;i++)
        out.write(reinterpret_cast<const char *>(cell[i]),sizeof(T)*cols);
}
/// Reads grid from a binary stream, one row at a time
template<class T> void Grid<T>::read(std::istream &in){
    for(int i=0;i<rows;i++)
        in.read(reinterpret_cast<char *>(cell[i]),sizeof(T)*cols);
}
#endif
