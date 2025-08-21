/* RPNCalc.h
 * Jesse Cool (jcool01)
 * 3/4/23
 * 
 * CS15 CalcYouLater
 * 
 * The header for the RPNCalc class, the functional class of CalcYouLater.
 * RPNCalc has only two callable public functions, the constructor and `run`;
 * the class is interacted with via std::cin. Private helper methods that
 * deal with specific inputs are also listed alongside their client-usable
 * commands
*/

#ifndef RPNCALC_H
#define RPNCALC_H

#include <iostream>
#include <string>

#include "DatumStack.h"

class RPNCalc {
public:
    void run();

private:
    DatumStack stack;

    bool handleInput(std::istream &input);

    void n(int n); // [int]
    void t(); // #t
    void f(); // #f
    void negate(); // not

    void clear(); // clear
    void drop(); // drop
    void dup(); // dup
    void swap(); // swap

    void print(); // print
    
    void arithmetic(std::string op);
    void comparison(std::string op);

    void rstring(std::istream &input); // [rstring]
    bool exec(); // exec
    bool file(); // file
    void iff(); // if

    bool got_int(std::string s, int *resultp);

    // Note: the `quit` command is implemented without a helper
};

#endif