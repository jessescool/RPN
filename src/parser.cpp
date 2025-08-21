/* parser.cpp
 * Jesse Cool (jcool01)
 * 2/27/23
 * 
 * CS15 CalcYouLater
 * 
 * The definition of the `parseRString` function, which takes
 * an istream and reads the pertinent operators and operands to formulate
 * a string that may be passed into our RPN calculator.
*/

#include <stdexcept>

#include "parser.h"

/* 
 * parseRString
 * Parameters: an input stream
 * Output/Effects: a string containing values computable by the RPN calc.
 * Purpose: converts information in an input stream into readable data
*/
std::string parseRString(std::istream &input) {
    std::string parsed = "{ ";

    std::string next;
    input >> next;
    while (next != "}") {
        if (next == "{") {
            parsed += parseRString(input);
        } else {
            parsed += next;
        }
        parsed += " ";

        if (input.eof()) {
            std::string eop = "reached end of program when searching for }";
            throw std::runtime_error(eop);
        } 
        input >> next;
    }
    parsed += "}";

    return parsed;
}