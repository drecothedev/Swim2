//
//  NumberExpression.hpp
//  Swim
//
//  Created by Andre jones on 11/23/26.
//

#ifndef NUMBEREXPR_H
#define NUMBEREXPR_H
#include "expression.h"
#include <stdio.h>

class NumberExpression: public Expression {
    double value;
public:
    explicit NumberExpression(double number) : value(number) {}
    double evaluate() const override {
        return value;
    }
    
    void accept(ExpressionVisitor& visitor) const override {
        visitor.visitNumberExpression(*this);
    }
    
    double getValue() const {
        return value;
    }
};

#endif /* NumberExpression_h*/
