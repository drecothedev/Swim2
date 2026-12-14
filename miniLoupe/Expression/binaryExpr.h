//
//  binaryExpr.hpp
//  miniLoupe
//
//  Created by Andre jones on 11/24/26.
//

#ifndef binaryExpr_h
#define binaryExpr_h

#include <stdio.h>
#include "expression.h"

class BinaryExpr : public Expression {
private:
    unique_ptr<Expression> lhs;
    unique_ptr<Expression> rhs;
    string op;
public:
    explicit BinaryExpr(unique_ptr<Expression> lhs, string op, unique_ptr<Expression> rhs) :  lhs(std::move(lhs)),
        rhs(std::move(rhs)),
        op(std::move(op))
    {}
    
    double evaluate() const override {
        double left = lhs->evaluate();
        double right = rhs->evaluate();
        
        if (op == "+") { return left + right; }
        if (op == "-") { return left - right; }
        if (op == "*") { return left * right; }
        if (op == "/") { return left / right; }
        return -10000000000000;
    }
    
};
#endif /* binaryExpr_hpp */
