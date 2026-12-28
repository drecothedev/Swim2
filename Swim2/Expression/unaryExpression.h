//
//  UnaryExpression.hpp
//  Swim
//
//  Created by Andre jones on 11/24/26.
//

#ifndef unaryExpression_h
#define unaryExpression_h
#include "expression.h"
#include "token.h"
#include <stdio.h>
/// Represents a prefix operation. Evaluation currently negates the operand.
class UnaryExpression : public Expression {
private:
    // Operand is the item that the operation is being performed.
    unique_ptr<Expression> operand;
    string op;
public:
    explicit UnaryExpression(unique_ptr<Expression> expression, string op = "-")
        : operand(std::move(expression)), op(std::move(op)) {}

    const string& getOperator() const {
        return op;
    }

    double evaluate(Environment& environment) const override {
        return -operand->evaluate(environment);
    }
    
    void accept(ExpressionVisitor& visitor) const override {
        visitor.visitUnaryExpression(*this);
    }
    
    Expression& getOperand() const {
        return *operand;
    }
};
#endif /* unaryExpression_h */
