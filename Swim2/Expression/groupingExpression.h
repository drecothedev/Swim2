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
/// Preserves parentheses in the syntax tree and delegates evaluation to the enclosed expression.
class GroupingExpression : public Expression {
private:
    unique_ptr<Expression> expression;
public:
    explicit GroupingExpression(unique_ptr<Expression> expression)
        : expression(std::move(expression)) {}
    
    double evaluate(Environment& environment) const override {
        return expression->evaluate(environment);
    }

    void accept(ExpressionVisitor& visitor) const override {
        visitor.visitGroupingExpression(*this);
    }
    
    const Expression& getExpression() const {
        return *expression;
    }
};
#endif /* groupingExpression_h */
