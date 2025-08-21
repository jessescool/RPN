/* parser.cpp
 * Jesse Cool (jcool01)
 * 2/27/23
 * 
 * CS15 CalcYouLater
 * 
 * The declaration of the `parseRString` function, which takes
 * an istream and reads the pertinent operators and operands to formulate
 * a string that may be passed into our RPN calculator.
*/

#ifndef PARSERSTRING_H
#define PARSERSTRING_H

#include <string>
#include <iostream>

std::string parseRString(std::istream &input);

#endif