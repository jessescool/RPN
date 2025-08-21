/* DatumStack.cpp
 * Jesse Cool (jcool01)
 * 2/27/23
 * 
 * CS15 CalcYouLater
 * 
 * The implementation of a stack data structure containing Datum objects.
 * Stack structures allow operations ONLY on the "top" object. This object can
 * be read and removed, and a new object may be places on top of it.
*/

#include <stdexcept>

#include "DatumStack.h"
    
    /* 
    * DatumStack()
    * Parameters: none
    * Output/Effects: initializes a new DS object with an empty stack
    * Purpose: default constructor for DatumStack
    */
    DatumStack::DatumStack() {};

    /* 
    * DatumStack(Datum data[], size)
    * Parameters: an array of bools, ints, or rstrings and its size
    * Output/Effects: initializes a new DS object with the provided arguments
    * Purpose: constructor for DS with supplied information
    */
    DatumStack::DatumStack(Datum data[], int size) {
        for (int i = 0; i < size; i++) {
            push(data[i]);
        }
    }

    /* 
    * isEmpty
    * Parameters: none
    * Output/Effects: bool, whether the stack is empty
    * Purpose: checks whether the stack is empty
    */
    bool DatumStack::isEmpty() { return stack.empty(); };

    /* 
    * clear
    * Parameters: none
    * Output/Effects: deletes all items in the stack, sets size to 0
    * Purpose: clears the stack
    */
    void DatumStack::clear() { 
        if (not isEmpty()) stack.clear();
    }

    /* 
    * size
    * Parameters: none
    * Output/Effects: int, the number of Data on the stack
    * Purpose: gets the current size of the stack
    */
    int DatumStack::size() { return stack.size(); };

    /* 
    * top
    * Parameters: none
    * Output/Effects: a Datum object
    * Purpose: returns the Datum object on the top of the stack
    */
    Datum DatumStack::top() { 
        if (isEmpty()) {
            throw std::runtime_error("empty_stack");
        }
        return stack.front(); 
    }

    /* 
    * pop
    * Parameters: none
    * Output/Effects: an altered stack
    * Purpose: removes the top item from the stack
    */
    void DatumStack::pop() { 
        if (isEmpty()) {
            throw std::runtime_error("empty_stack");
        }
        stack.pop_front();
    }

    /* 
    * push
    * Parameters: a Datum instance
    * Output/Effects: an altered stack
    * Purpose: pushes the provided item to the top of the stack
    */
    void DatumStack::push(Datum d) { stack.push_front(d); };