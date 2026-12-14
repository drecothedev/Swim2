//
//  Error.cpp
//  miniLoupe
//
//  Created by Andre jones on 11/19/26.
//

#include "error.h"

Error::Error(int l, string m) {
    line = l;
    message = m;
    unexpectedCharacter = '\0'; 
}
Error::Error(int l, string m, char c) {
    line = l;
    message = m;
    unexpectedCharacter = c;
}
void Error::addError(Error e) {
    if (errorCount < 10) {
        errors[errorCount] = &e;
        errorCount++;
        return;
    }
    cout << "Too many errors emitted. Please correct the listed above. Exiting program." << endl;
}

ostream& operator<<(ostream& out, const Error& e) {
    out << "Error found on line: " << e.line << ": " << e.message << endl;
    return out;
}
