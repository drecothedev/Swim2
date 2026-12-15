//
//  groupingExpression.hpp
//  Swim
//
//  Created by Andre jones on 11/24/26.
//

#ifndef groupingExpression_h
#define groupingExpression_h
#include "expression.h"
#include <stdio.h>
class GroupingExpression : public Expression {
private:
    unique_ptr<Expression> expression;
public:
    explicit GroupingExpression(unique_ptr<Expression> expression)
        : expression(std::move(expression)) {}
    
    double evaluate() const override {
        return expression->evaluate();
    }

    void accept(ExpressionVisitor& visitor) const override {
        visitor.visitGroupingExpression(*this);
    }
};
#endif /* groupingExpression_h */
