/* DatumStack.h
 * Jesse Cool (jcool01)
 * 2/27/23
 * 
 * CS15 CalcYouLater
 * 
 * The header for a stack of Datum objects based on the std::list template.
 * Stacks may be only read or written at their top element.
*/

#ifndef DATUMSTACK_H
#define DATUMSTACK_H

#include <list>
#include "Datum.h"

class DatumStack {
public:
    DatumStack();
    DatumStack(Datum data[], int size);

    bool isEmpty();
    void clear();
    int size();

    Datum top();
    void pop();
    void push(Datum d);

private:
    std::list<Datum> stack;
};

#endif