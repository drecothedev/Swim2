//
//  Statement.hpp
//  miniLoupe
//
//  Created by Andre jones on 12/6/26.
//
/*
 Abstract base class for statements. 
 */

#ifndef Statement_h
#define Statement_h

#include <stdio.h>
class Statement {
public:
    virtual ~Statement() = default;
    virtual void execute() const = 0;
};
#endif /* Statement_hpp */
