//
//  expressionStatement.hpp
//  Swim
//
//  Created by Andre jones on 12/6/26.
//

#ifndef expressionStatement_hpp
#define expressionStatement_hpp

#include <stdio.h>
#include "expression.h"
#include "statement.h"

/// Evaluates a standalone expression and discards the result.
class ExpressionStatement : public Statement {
private:
    unique_ptr<Expression> expression;

public:
    explicit ExpressionStatement(unique_ptr<Expression> expression)
        : expression(std::move(expression)) {}

    void accept(StatementVisitor& visitor) const override {
        visitor.visitExpressionStatement(*this);
    }

    const Expression& getExpression() const override {
        return *expression;
    }

    void execute(Environment& environment) const override {
        (void)expression->evaluate(environment);
    }
};

#endif /* expressionStatement_hpp */
