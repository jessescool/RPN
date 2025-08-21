/* main.cpp
 * Jesse Cool (jcool01)
 * 3/4/23
 * 
 * CS15 CalcYouLater
 * 
 * The executer for the CalcYouLater program, which initializes and runs a
 * RPNCalc instance.
*/

#include "RPNCalc.h"

using namespace std;

/*
 * main
 * Parameters: none
 * Output/Effects: initializes an RPNCalc object and calls the `run` method
 * Purpose: executor for CalcYouLater
*/
int main() {
    RPNCalc calculator;
    calculator.run();

    return 0;
}
