/* Datum.h
 * Jesse Cool (jcool01)
 * 2/27/23
 * 
 * CS15 CalcYouLater
 * 
 * The header for the Datum class, which represents a single value in the
 * calculator. A Datum can store an integer, boolean, or rstring (a string
 * representing executable code). Datum provides type-safe access to its
 * stored value and string representation capabilities.
*/

#ifndef DATUM_H
#define DATUM_H

#include <string>

class Datum {
public:
    // Constructors for different types
    Datum(int i);
    Datum(bool b);  
    Datum(std::string s);
    
    // Copy constructor
    Datum(const Datum &other);
    
    // Assignment operator
    Datum &operator=(const Datum &other);
    
    // Destructor
    ~Datum();

    // Type checking methods
    bool isInt() const;
    bool isBool() const;
    bool isRString() const;

    // Getter methods (throw runtime_error if wrong type)
    int getInt() const;
    bool getBool() const;
    std::string getRString() const;

    // String representation
    std::string toString() const;

    // Comparison operators
    bool operator==(const Datum &other) const;
    bool operator<(const Datum &other) const;

private:
    enum DatumType { INT, BOOL, RSTRING };
    DatumType type;
    
    // Union to store the actual data
    union {
        int i;
        bool b;
        std::string *s;  // Use pointer for string to avoid constructor issues in union
    } value;
    
    // Helper methods
    void cleanup();
    void copy(const Datum &other);
};

#endif
