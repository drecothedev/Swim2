//
//  UnaryExpr.hpp
//  miniLoupe
//
//  Created by Andre jones on 11/24/26.
//

#ifndef UNARYEXPR_H
#define UNARYEXPR_H
#include "expression.h"
#include <stdio.h>
class UnaryExpr : public Expression {
private:
    // Operand is the item that the operation is being performed.
    unique_ptr<Expression> operand;
public:
    explicit UnaryExpr(unique_ptr<Expression> e) : operand(std::move(e)) {}
    double evaluate() const override {
        return -operand->evaluate();
    }
};
#endif /* UnaryExpr_hpp */
