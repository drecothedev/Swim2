//
//  UnaryExpression.hpp
//  Swim
//
//  Created by Andre jones on 11/24/26.
//

#ifndef UNARYEXPR_H
#define UNARYEXPR_H
#include "expression.h"
#include <stdio.h>
class UnaryExpression : public Expression {
private:
    // Operand is the item that the operation is being performed.
    unique_ptr<Expression> operand;
public:
    explicit UnaryExpression(unique_ptr<Expression> expression)
        : operand(std::move(expression)) {}
    double evaluate() const override {
        return -operand->evaluate();
    }
};
#endif /* UnaryExpression_hpp */
