/* RPNCalc.cpp
 * Jesse Cool (jcool01)
 * 3/4/23
 * 
 * CS15 CalcYouLater
 * 
 * The implementation of the RPNCalc class, which implements the majority of
 * calculator function within CalcYouLater. RPNCalc runs the query loop which
 * handles client input and contains methods to handle each type of input.
*/

#include <algorithm>
#include <string>
#include <iostream>
#include <fstream>
#include <stdexcept>
#include <sstream>

#include "RPNCalc.h"
#include "parser.h"

typedef RPNCalc RPN;

/*
 * run
 * Parameters: none
 * Output/Effects: puts the client into a query loop
 * Purpose: "runs" the calculator, prompting for input until `quit` is called
*/
void RPN::run() {
    bool running = true;

    while (running) {
        try {
            running = handleInput(std::cin);
        } catch (const std::runtime_error &e) {
            std::cerr << "Error: " << e.what() << std::endl;
        }
    }
    std::cerr << "Thank you for using CalcYouLater." << std::endl;
};


/*
 * handleInput
 * Parameters: a reference to an istream
 * Output/Effects: bool, whether the program should continue running; triggers
 * other actions via calling other functions
 * Purpose: handles client input via cin, called within the query loop
*/
bool RPN::handleInput(std::istream &input) {
    std::string cmd; bool valid = false;
    if (not (input >> cmd)) return false;
    if (cmd == "quit") return false;

    int foundInt;
    if (got_int(cmd, &foundInt)) {
        n(foundInt), valid = true;
    }
    if (cmd == "#t") t(), valid = true;
    if (cmd == "#f") f(), valid = true;
    if (cmd == "not") negate(), valid = true;
    if (cmd == "clear") clear(), valid = true;
    if (cmd == "drop") drop(), valid = true;
    if (cmd == "dup") dup(), valid = true;
    if (cmd == "swap") swap(), valid = true;
    if (cmd == "print") print(), valid = true;
    if (cmd == "+" or cmd == "-" or cmd == "*" or cmd == "/" or cmd == "mod") {
        arithmetic(cmd), valid = true;
    }
    if (cmd == "<" or cmd == "<=" or cmd == ">" or cmd == ">=" or cmd == "==") {
        comparison(cmd), valid = true;
    }
    if (cmd == "{") rstring(input), valid = true;
    if (cmd == "exec") return exec();
    if (cmd == "file") return file(), valid = true;
    if (cmd == "if") return iff(), valid = true;
    if (not valid) std::cerr << cmd << ": unimplemented" << std::endl;
    return true;
}

/*
 * n
 * Parameters: an integer
 * Output/Effects: void, but pushes the parameter to the stack
 * Purpose: used to push integers
*/
void RPN::n(int n) {
    Datum num(n);
    stack.push(num);
}

/*
 * t
 * Parameters: none
 * Output/Effects: void, but pushes #t to the stack
 * Purpose: used to push true booleans to the stack
*/
void RPN::t() {
    Datum b(true);
    stack.push(b);
}

/*
 * f
 * Parameters: none
 * Output/Effects: void, but pushes #f to the stack
 * Purpose: used to push false booleans to the stack
*/
void RPN::f() {
    Datum b(false);
    stack.push(b);
}

/*
 * negate
 * Parameters: none
 * Output/Effects: void, inverses top stack member, or throws
 * Purpose: flips the top stack item, IF it is a bool
*/
void RPN::negate() {
    Datum b(not stack.top().getBool());
    stack.pop();
    stack.push(b);
}

/*
 * clear
 * Parameters: none
 * Output/Effects: void, clears the stack
 * Purpose: used to clear the calculator buffer
*/
void RPN::clear() {
    stack.clear();
}

/*
 * drop
 * Parameters: none
 * Output/Effects: void, removes the top item on the stack
 * Purpose: used to drop a member of calculator buffer
*/
void RPN::drop() {
    stack.pop();
}

/*
 * dup
 * Parameters: none
 * Output/Effects: void, but if able, duplicates top stack member
 * Purpose: used to duplicate the top member of the calculator stack
*/
void RPN::dup() {
    Datum copy(stack.top()); // recall we have a deep copy constructor
    stack.push(copy);
}

/*
 * swap
 * Parameters: none
 * Output/Effects: if >= 2 stack members, swaps their position
 * Purpose: swaps the ultimate and penultimate items on the calc. stack
*/
void RPN::swap() {
    Datum newBottom(stack.top());
    stack.pop();
    Datum newTop(stack.top());
    stack.pop();

    stack.push(newBottom);
    stack.push(newTop);
}

/*
 * print
 * Parameters: none
 * Output/Effects: void, but outputs the top stack member to cout
 * Purpose: prints the top stack value such that the client may see it
*/
void RPN::print() {
    std::cout << stack.top().toString() << std::endl;
}

/*
 * arithmetic
 * Parameters: a string, representing the requested arithmetic operator
 * Output/Effects: pushes a new int to the stack (can throw)
 * Purpose: takes the top two stack members, performs the selected operator
 * in accordance with postfix notation
*/
void RPN::arithmetic(std::string op) {
    int second = stack.top().getInt();
    stack.pop();
    int first = stack.top().getInt();
    stack.pop();

    int value;
    if (op == "+") value = first + second;
    if (op == "-") value = first - second;
    if (op == "*") value = first * second;
    if (op == "/") {
        if (second == 0) throw std::runtime_error("division by 0.");
        value = first / second;
    }
    if (op == "mod") {
        if (second == 0) throw std::runtime_error("division by 0.");
        value = first % second;
    }

    Datum product(value);
    stack.push(product);
}

/*
 * comparison
 * Parameters: a string, representing the requested comparative operator
 * Output/Effects: pushes a new bool to the stack (can throw)
 * Purpose: compares (via the usual operators) the first and second
 * item of the stack, popping them both and returning the result of their
 * comparison
*/
void RPN::comparison(std::string op) {
    Datum second(stack.top());
    stack.pop();
    Datum first(stack.top());
    stack.pop();

    bool value;

    if (op == "==") value = first.operator==(second);

    if (op == "<") value = first.operator<(second);
    if (op == "<=") {
        value = (first.operator<(second) or first.operator==(second));
    }

    if (op == ">") value = second.operator<(first);
    if (op == ">=") {
        value = (second.operator<(first) or first.operator==(second));
    }

    Datum product(value);
    stack.push(product);
}

/*
 * rstring
 * Parameters: a reference to an istream, called when `}` is encountered
 * Output/Effects: reads the istream until encountering a parallel }, then
 * pushes the provided string to the stack
 * Purpose: reads, creates, and pushes rstring Datum objects to the calculator
 * stack
*/
void RPN::rstring(std::istream &input) {
    std::string rstring = parseRString(input);
    Datum d(rstring);
    stack.push(d);
}

/*
 * exec
 * Parameters: none
 * Output/Effects: executes the relevant function for each member of the
 * provided rstring (at the top of the stack)
 * Purpose: exec[utes] the instructions contained within an rstring if one
 * exists at the top of the stack
*/
bool RPN::exec() {
    if (not stack.top().isRString()) {
        throw std::runtime_error("cannot execute non rstring");
    }

    std::string rstring = stack.top().getRString();
    stack.pop();
    rstring = rstring.substr(1, rstring.length() - 2);

    std::istringstream rstream(rstring);

    // Ugly solution incoming:
    std::string trash;
    while (rstream >> trash) {
        for (int i = 0; i < int(trash.length()); i++) rstream.unget();
        if (not handleInput(rstream)) return false;
    }
    return true;
}

/*
 * file
 * Parameters: none
 * Output/Effects: accesses an rstring, reads a filename, executes all
 * instructions within the file (which has extension .cylc)
 * Purpose: used to implement subalgorithms within RPNCalc, via .cyl and .cycl
 * files; this function reads an rstring (which must be the top element of the
 * stack) and executes the information within the related file (or throws an
 * error)
*/
bool RPN::file() {
    if (not stack.top().isRString()) {
        throw std::runtime_error("file operand not rstring");
    }

    std::string rfilename = stack.top().getRString();
    stack.pop();

    /* getting the filename */
    std::string filename;
    std::istringstream isolator(rfilename);
    isolator >> filename;
    isolator >> filename;
    /* got it */

    std::ifstream program(filename);
    if (program.fail()) {
        std::cerr << "Unable to read " << filename << std::endl;
        return true;
    }

    // Ugly solution incoming:
    std::string trash;
    while (program >> trash) {
        for (int i = 0; i < int(trash.length()); i++) program.unget();
        if (not handleInput(program)) return false;
    }

    return true;
}

/*
 * iff
 * Parameters: none
 * Output/Effects: pops three elements: rstring1, rstring2, bool (or throws),
 * executes rstring2 if true, rstring 1 if false, and throws otherwize; see
 * `exec` for more information about rstring execution
 * Purpose: comparison of two rstrings, gives ability for calculator to keep
 * certain instructions within rstrings until needed etc; One of the more
 * complex and interesting commands in RPNCalc
*/
void RPN::iff() {
    Datum falseCase(stack.top());
    stack.pop();

    Datum trueCase(stack.top());
    stack.pop();

    Datum testCondition(stack.top());
    stack.pop();

    if ((not trueCase.isRString()) or (not falseCase.isRString())) {
        std::cerr << "Error: expected rstring in if branch" << std::endl;
        return;
    }

    if (not testCondition.isBool()) {
        std::cerr << "Error: expected boolean in if test" << std::endl;
        return;
    }

    if (testCondition.getBool()) {
        stack.push(trueCase);
    } else {
        stack.push(falseCase);
    }
    exec();
}

// Implemented by CS15 Staff
bool RPN::got_int(std::string s, int *resultp) {
        /* Holds the first non-whitespace character after the integer */
        char extra;
        return sscanf(s.c_str(), " %d %c", resultp, &extra) == 1;
}
