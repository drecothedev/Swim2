//
//  Error.hpp
//  miniLoupe
//
//  Created by Andre jones on 11/19/26.
//

#ifndef Error_h
#define Error_h

#include <stdio.h>
#include <iostream>
using namespace std;
class Error {
private:
    int line;
    string message;
    Error* errors[10];
    int errorCount;
    char unexpectedCharacter;
public:
    // General Error with message
    Error(int, string);
    // Unexpected character error message
    Error(int, string, char);
    void addError(Error);
    friend ostream& operator<<(ostream&,const Error&);
};
#endif /* Error_hpp */
