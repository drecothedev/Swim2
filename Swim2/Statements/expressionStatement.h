//
//  expressionStatement.hpp
//  miniLoupe
//
//  Created by Andre jones on 12/6/26.
//

#ifndef expressionStatement_hpp
#define expressionStatement_hpp

#include <stdio.h>
#include "expression.h"
#include "statement.h"

class ExpressionStatement : public Statement {
private:
    unique_ptr<Expression> expression;

public:
    explicit ExpressionStatement(unique_ptr<Expression> expression)
        : expression(std::move(expression)) {}

    void execute() const override {
        (void)expression->evaluate();
    }
};

#endif /* expressionStatement_hpp */
