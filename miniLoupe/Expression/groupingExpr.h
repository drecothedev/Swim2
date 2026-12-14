//
//  groupingExpr.hpp
//  miniLoupe
//
//  Created by Andre jones on 11/24/26.
//

#ifndef groupingExpr_h
#define groupingExpr_h
#include "expression.h"
#include <stdio.h>
class GroupingExpr : public Expression {
private:
    unique_ptr<Expression> expr;
public:
    explicit GroupingExpr(unique_ptr<Expression> expr) : expr(std::move(expr)) {}
    
    double evaluate() const override {
        return expr->evaluate();
    }
};
#endif /* groupingExpr_hpp */
