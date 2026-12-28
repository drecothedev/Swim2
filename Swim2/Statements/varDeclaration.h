//
//  varDeclaration.hpp
//  Swim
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
    unique_ptr<Expression> initializer;
public:
    explicit VarDeclaration(string name, unique_ptr<Expression> initializer)
        : name(name),
    initializer(std::move(initializer)) {}
    virtual void execute(Environment& environment, std::ostream&) const override {
        environment.define(name, initializer->evaluate(environment));
    }
};
#endif /* varDeclaration_h */
