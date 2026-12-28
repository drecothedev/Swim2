//
//  NumberExpression.hpp
//  Swim
//
//  Created by Andre jones on 11/23/26.
//

#ifndef numberExpression_h
#define numberExpression_h
#include "expression.h"
#include <stdio.h>

/// Stores a numeric literal and returns its value when evaluated.
class NumberExpression: public Expression {
    double value;
public:
    explicit NumberExpression(double number) : value(number) {}
    double evaluate(Environment&) const override {
        return value;
    }
    
    void accept(ExpressionVisitor& visitor) const override {
        visitor.visitNumberExpression(*this);
    }
    
    double getValue() const {
        return value;
    }
};

#endif /* numberExpression_h */
