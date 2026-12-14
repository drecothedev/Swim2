//
//  NumberExpr.hpp
//  miniLoupe
//
//  Created by Andre jones on 11/23/26.
//

#ifndef NUMBEREXPR_H
#define NUMBEREXPR_H
#include "expression.h"
#include <stdio.h>

class NumberExpr: public Expression {
    double value;
public:
    explicit NumberExpr(double number) : value(number) {}
    double evaluate() const override {
        return value;
    }
};

#endif /* NumberExpr_h*/
