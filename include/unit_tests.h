/* unit_tests.h
 * Jesse Cool (jcool01)
 * 2/28/23
 *
 * CS15 CalcYouLater
 *
 * Currently, tests for the `parseRString` fuction. Each void function creates
 * a new main file and asserts that various uses of `parseRString` produce
 * valid inputs with the <cassert> library.
*/

#include <string>
#include <sstream>
#include <iostream>
#include <cassert>

#include "parser.h"
#include "Datum.h"
#include "DatumStack.h"

// parseRString ----------

// Making sure I can create an istringstream
void stringstream() {
    std::string test = ".... and { 1 2 3 { 4 5 6 } 7 8 9 }";
    std::istringstream ss(test);

    assert(ss.str() == ".... and { 1 2 3 { 4 5 6 } 7 8 9 }");
}

// Passing a regular rstring to parseRString
void regular_string_parseRString() {
    std::string test = " the quick brown fox jumps }";
    std::istringstream ss(test);

    std::string parsed = parseRString(ss);
    assert(parsed == "{ the quick brown fox jumps }");
}

// ...and a singleton
void singleton_string_parseRString() {
    std::string test = " tempest }";
    std::istringstream ss(test);

    std::string parsed = parseRString(ss);
    assert(parsed == "{ tempest }");
}

// ...and a multi-nested variant
void stacked_string_parseRString() {
    std::string test = " tempest { he { was { mine } my } dearest } prince }";
    std::istringstream ss(test);

    std::string parsed = parseRString(ss);
    assert(parsed == "{ tempest { he { was { mine } my } dearest } prince }");
}

// ...and just with chars this time
void regular_char_parseRString() {
    std::string test = " 1 2 3 { 4 5 6 } 7 8 9 }";
    std::istringstream ss(test);

    std::string parsed = parseRString(ss);
    assert(parsed == "{ 1 2 3 { 4 5 6 } 7 8 9 }");
}

// ...singleton char
void singleton_char_parseRString() {
    std::string test = " 1 }";
    std::istringstream ss(test);

    std::string parsed = parseRString(ss);
    assert(parsed == "{ 1 }");
}

// ...testing filename (should be no different)
void filename_parseRString() {
     std::string test1 = " 20.syl }";
    std::istringstream ss1(test1);

    std::string parsed1 = parseRString(ss1);
    assert(parsed1 == "{ 20.syl }");
}

// ...and finally the empty set
void empty_parseRString() {
    std::string test1 = " }";
    std::istringstream ss1(test1);

    std::string parsed1 = parseRString(ss1);
    assert(parsed1 == "{ }");
}

// ----------


// DatumStack ----------

// Testing default init for an empty DatumStack
void DS_empty_default() {
    DatumStack ds;
    assert(ds.size() == 0);
    assert(ds.isEmpty());
}

// Testing a DS with Datum of every type
void DS_regular_all_elements() {
    DatumStack ds;
    for (int i = 0; i < 30; i++) {
        Datum one("one");
        Datum two(2);
        Datum three(true);

        ds.push(one);
        ds.push(two);
        ds.push(three);
    }
    assert(ds.size() == 90);
}

// Adds 100000 Datum items, stress testing purposes
void DS_stress_test() {
    DatumStack ds;
    for (int i = 0; i < 100000; i++) {
        Datum one("one");
        ds.push(one);
    }
    assert(ds.size() == 100000);
}

// Initializing singleton DS
void DS_singleton_inits() {
    Datum arr[1] = {Datum(1)};
    DatumStack ds(arr, 1);
    assert(ds.size() == 1);
}

// Popping all elements, no more or fewer
void DS_pop_all() {
    DatumStack ds;
    for (int i = 0; i < 30; i++) {
        Datum one("one");
        Datum two(2);
        Datum three(true);

        ds.push(one);
        ds.push(two);
        ds.push(three);
    }
    for (int i = 0; i < 90; i++) {
        ds.pop();
    }
}

// Regular clear test
void DS_clear() {
    DatumStack ds;
    for (int i = 0; i < 30; i++) {
        Datum one("one");
        Datum two(2);
        Datum three(true);

        ds.push(one);
        ds.push(two);
        ds.push(three);
    }
    ds.clear();
    assert(ds.isEmpty());
}

// Clear an empty DS
void DS_clear_empty() {
    DatumStack ds;
    assert(ds.isEmpty());
    ds.clear();
    assert(ds.isEmpty());
}

// Regular check for isEmpty
void DS_isEmpty() {
    DatumStack ds;
    Datum d(1);
    ds.push(d);
    assert(ds.size() == 1);
    ds.clear();
    assert(ds.isEmpty());
}

// Checking size upon existing elements
void DS_size_multiple() {
    DatumStack ds;
    for (int i = 0; i < 30; i++) {
        Datum one("one");
        Datum two(2);
        Datum three(true);

        ds.push(one);
        ds.push(two);
        ds.push(three);
    }
    assert(ds.size() == 90);
}

// Size for singletons
void DS_size_single() {
    DatumStack ds;
    Datum d(1);
    ds.push(d);
    assert(ds.size() == 1);
}

// Empty size test
void DS_size_empty() {
    DatumStack ds;
    assert(ds.size() == 0);
}

// Taking regular top elements from singletons and full DS
void DS_top() {
    DatumStack ds;
    Datum d(1);
    ds.push(d);
    assert(ds.top().getInt() == 1);
}


// Regular pop test
void DS_pop() {
    DatumStack ds;
    for (int i = 0; i < 30; i++) {
        Datum one("one");
        Datum two(2);
        Datum three(true);

        ds.push(one);
        ds.push(two);
        ds.push(three);
    }
    ds.pop();
    assert(ds.top().getInt() == 2);
}

// Pushing to em empty DS
void DS_push_empty() {
    DatumStack ds;
    Datum d(1);
    ds.push(d);
    assert(ds.size() == 1);
}

// Pushing many elements
void DS_push_many() {
    DatumStack ds;
    for (int i = 0; i < 30; i++) {
        Datum one("one");
        Datum two(2);
        Datum three(true);

        ds.push(one);
        ds.push(two);
        ds.push(three);
    }
    assert(ds.size() == 90);
}

// ----------

/* The RPNCalc class is tested via diff, see the README for more info */
/* This framework handles testing throwers more easily */