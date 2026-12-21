/* File:   Tally.h
 * Author: Xavier McCleod, Created on December 17th, 2026
 * Purpose: Template class that keeps the count, smallest, largest and average of any numbers */
#ifndef TALLY_H
#define TALLY_H

/// Running statistics for values of type T (any number type)
template<class T> class Tally {
    private:
        T   lo;    ///< Smallest value so far
        T   hi;    ///< Largest value so far
        T   sum;   ///< Total of all values
        int n;     ///< How many values were added
    public:
        Tally():lo(),hi(),sum(),n(0){}
        void add(T v);
        Tally &operator+=(T v);
        int count() const {return n;}
        T smallest() const {return lo;}
        T largest() const {return hi;}
        double mean() const;
};

/// Adds a value to the statistics
template<class T> void Tally<T>::add(T v){
    if(n==0||v<lo)lo=v;
    if(n==0||v>hi)hi=v;
    sum=sum+v;
    n++;
}
/// Adds a value and returns the tally, so that values can be added with +=
template<class T> Tally<T> &Tally<T>::operator+=(T v){
    add(v);
    return *this;
}
/// Returns average of the values, or 0 if there are none
template<class T> double Tally<T>::mean() const {
    return n==0?0.0:static_cast<double>(sum)/n;
}
#endif
