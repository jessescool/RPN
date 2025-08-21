/* Datum.cpp
 * Jesse Cool (jcool01)
 * 2/27/23
 * 
 * CS15 CalcYouLater
 * 
 * The implementation of the Datum class, which represents a single value
 * that can be an integer, boolean, or rstring. Provides type-safe storage
 * and access to values used by the calculator.
*/

#include <stdexcept>
#include "Datum.h"

/*
 * Datum(int)
 * Parameters: an integer value
 * Output/Effects: creates a Datum storing an integer
 * Purpose: constructor for integer Datum
 */
Datum::Datum(int i) {
    type = INT;
    value.i = i;
}

/*
 * Datum(bool)  
 * Parameters: a boolean value
 * Output/Effects: creates a Datum storing a boolean
 * Purpose: constructor for boolean Datum
 */
Datum::Datum(bool b) {
    type = BOOL;
    value.b = b;
}

/*
 * Datum(string)
 * Parameters: a string value (typically an rstring)
 * Output/Effects: creates a Datum storing a string
 * Purpose: constructor for rstring Datum
 */
Datum::Datum(std::string s) {
    type = RSTRING;
    value.s = new std::string(s);
}

/*
 * Datum(const Datum &)
 * Parameters: another Datum to copy
 * Output/Effects: creates a deep copy of the other Datum
 * Purpose: copy constructor
 */
Datum::Datum(const Datum &other) {
    copy(other);
}

/*
 * operator=
 * Parameters: another Datum to assign from
 * Output/Effects: makes this Datum a deep copy of other
 * Purpose: assignment operator
 */
Datum &Datum::operator=(const Datum &other) {
    if (this != &other) {
        cleanup();
        copy(other);
    }
    return *this;
}

/*
 * ~Datum
 * Parameters: none
 * Output/Effects: frees any dynamically allocated memory
 * Purpose: destructor
 */
Datum::~Datum() {
    cleanup();
}

/*
 * isInt
 * Parameters: none
 * Output/Effects: returns true if this Datum stores an integer
 * Purpose: type checking
 */
bool Datum::isInt() const {
    return type == INT;
}

/*
 * isBool
 * Parameters: none
 * Output/Effects: returns true if this Datum stores a boolean
 * Purpose: type checking
 */
bool Datum::isBool() const {
    return type == BOOL;
}

/*
 * isRString
 * Parameters: none
 * Output/Effects: returns true if this Datum stores an rstring
 * Purpose: type checking
 */
bool Datum::isRString() const {
    return type == RSTRING;
}

/*
 * getInt
 * Parameters: none
 * Output/Effects: returns the integer value or throws runtime_error
 * Purpose: safely retrieves integer value
 */
int Datum::getInt() const {
    if (type != INT) {
        throw std::runtime_error("datum not an integer");
    }
    return value.i;
}

/*
 * getBool
 * Parameters: none  
 * Output/Effects: returns the boolean value or throws runtime_error
 * Purpose: safely retrieves boolean value
 */
bool Datum::getBool() const {
    if (type != BOOL) {
        throw std::runtime_error("datum not a boolean");
    }
    return value.b;
}

/*
 * getRString
 * Parameters: none
 * Output/Effects: returns the rstring value or throws runtime_error
 * Purpose: safely retrieves rstring value
 */
std::string Datum::getRString() const {
    if (type != RSTRING) {
        throw std::runtime_error("datum not an rstring");
    }
    return *(value.s);
}

/*
 * toString
 * Parameters: none
 * Output/Effects: returns string representation of the Datum
 * Purpose: provides printable representation for any Datum type
 */
std::string Datum::toString() const {
    switch (type) {
        case INT:
            return std::to_string(value.i);
        case BOOL:
            return value.b ? "#t" : "#f";
        case RSTRING:
            return *(value.s);
        default:
            return ""; // Should never reach here
    }
}

/*
 * operator==
 * Parameters: another Datum to compare with
 * Output/Effects: returns true if both Datums have same type and value
 * Purpose: equality comparison for Datums
 */
bool Datum::operator==(const Datum &other) const {
    if (type != other.type) {
        return false;
    }
    
    switch (type) {
        case INT:
            return value.i == other.value.i;
        case BOOL:
            return value.b == other.value.b;
        case RSTRING:
            return *(value.s) == *(other.value.s);
        default:
            return false;
    }
}

/*
 * operator<
 * Parameters: another Datum to compare with  
 * Output/Effects: returns true if this Datum is less than other
 * Purpose: less-than comparison for Datums (only works for same type)
 */
bool Datum::operator<(const Datum &other) const {
    if (type != other.type) {
        throw std::runtime_error("cannot compare different types");
    }
    
    switch (type) {
        case INT:
            return value.i < other.value.i;
        case BOOL:
            return value.b < other.value.b; // false < true in C++
        case RSTRING:
            return *(value.s) < *(other.value.s);
        default:
            return false;
    }
}

/*
 * cleanup
 * Parameters: none
 * Output/Effects: frees dynamically allocated memory if rstring
 * Purpose: helper for destructor and assignment
 */
void Datum::cleanup() {
    if (type == RSTRING) {
        delete value.s;
    }
}

/*
 * copy
 * Parameters: another Datum to copy from
 * Output/Effects: makes this Datum a deep copy of other
 * Purpose: helper for copy constructor and assignment
 */
void Datum::copy(const Datum &other) {
    type = other.type;
    switch (type) {
        case INT:
            value.i = other.value.i;
            break;
        case BOOL:
            value.b = other.value.b;
            break;
        case RSTRING:
            value.s = new std::string(*(other.value.s));
            break;
    }
}
