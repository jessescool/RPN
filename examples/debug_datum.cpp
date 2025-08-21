#include <iostream>
#include "Datum.h"

using namespace std;

int main() {
    Datum rstring_datum("Iron Butterfly");
    cout << "Type check - isRString: " << rstring_datum.isRString() << endl;
    cout << "Type check - isBool: " << rstring_datum.isBool() << endl;
    cout << "Type check - isInt: " << rstring_datum.isInt() << endl;
    cout << "toString(): " << rstring_datum.toString() << endl;
    
    if (rstring_datum.isRString()) {
        cout << "getRString(): " << rstring_datum.getRString() << endl;
    }
    
    return 0;
}
