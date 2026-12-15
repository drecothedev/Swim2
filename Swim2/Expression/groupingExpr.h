//
//  groupingExpr.hpp
//  Swim
//
//  Created by Andre jones on 11/24/26.
//

#ifndef groupingExpr_h
#define groupingExpr_h
#include "expression.h"
#include <stdio.h>
class GroupingExpression : public Expression {
private:
    unique_ptr<Expression> expr;
public:
    explicit GroupingExpression(unique_ptr<Expression> expr) : expr(std::move(expr)) {}
    
    double evaluate() const override {
        return expr->evaluate();
    }
    
    void accept(ExpressionVisitor& visitor) const override {
        visitor.visitGroupingExpression(*this);
    }
};
#endif /* groupingExpr_hpp */
