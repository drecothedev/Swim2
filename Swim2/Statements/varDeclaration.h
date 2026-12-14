//
//  varDeclaration.hpp
//  miniLoupe
//
//  Created by Andre jones on 12/8/26.
//

#ifndef varDeclaration_h
#define varDeclaration_h

#include <stdio.h>
#include "statement.h"
#include "expression.h"
#include "token.h"
class VarDeclaration: public Statement {
private:
    string name;
    unique_ptr<Expression> e;
public:
    explicit VarDeclaration(string name, unique_ptr<Expression> e)
        : name(name),
    e(std::move(e)) {}
    virtual void execute() const override {
        
    }
};
#endif /* varDeclaration_h */
