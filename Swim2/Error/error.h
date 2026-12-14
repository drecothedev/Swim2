//
//  Error.hpp
//  miniLoupe
//
//  Created by Andre jones on 11/19/26.
//
/*
 This class will act as a purely abstract base class for errors within miniLoupe. This class will be built upon by specific types of errors. These being lexical, parsing, and runtime errors. Each errror should contain a message that clarifies issue and nudges user into the correct direction of correcting issue.
 */

#ifndef Error_h
#define Error_h

#include <stdio.h>
#include <iostream>
#include <string>
using namespace std;
class Error {
protected:
    int line;
    string message;
    
public:
    // virtual destructor allows child classes to destroy allocated memory.
    virtual ~Error() = default;
    virtual void displayError() const = 0; 
};
#endif /* Error_h */
