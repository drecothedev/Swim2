//
//  Error.hpp
//  Swim
//
//  Created by Andre jones on 11/19/26.
//

#ifndef Error_h
#define Error_h

#include <stdio.h>
#include <iostream>
#include <string>
using namespace std;
/// Stores the source line and diagnostic message. Each error type defines how to display them.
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
