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
/// Stores a variable name and its initializer expression.
class VarDeclaration: public Statement {
private:
    string name;
    unique_ptr<Expression> initializer;
public:
    explicit VarDeclaration(string name, unique_ptr<Expression> initializer)
        : name(std::move(name)),
    initializer(std::move(initializer)) {}
    void accept(StatementVisitor& visitor) const override {
        visitor.visitVarDeclaration(*this);
    }

    const Expression& getExpression() const override {
        return *initializer;
    }

    const string& getName() const {
        return name;
    }

    void execute(Environment& environment) const override {
        environment.define(name, initializer->evaluate(environment));
    }
};
#endif /* varDeclaration_h */
