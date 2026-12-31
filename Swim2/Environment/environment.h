//
//  environment.hpp
//  Swim
//
//  Created by Andre jones on 12/9/26.
//

#ifndef environment_hpp
#define environment_hpp

#include <string>
#include <unordered_map>
#include "swimType.h"
#include "tableEntry.h"
using namespace std;

/// Stores numeric variables by name.
class Environment {
private:
    unordered_map<string, double> variables;
public:
    void define(string,double);
    // look up variable by name
    double get(string);
    // check if name exist
    bool contains(string);
    
    
    
};
#endif /* environment_hpp */
