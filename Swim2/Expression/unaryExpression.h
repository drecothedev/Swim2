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
<<<<<<< Updated upstream:Swim2/Expression/unaryExpression.h
    explicit UnaryExpression(unique_ptr<Expression> expression)
        : operand(std::move(expression)) {}
=======
    explicit UnaryExpression(unique_ptr<Expression> e) : operand(std::move(e)) {}
    
>>>>>>> Stashed changes:Swim2/Expression/unaryExpr.h
    double evaluate() const override {
        return -operand->evaluate();
    }
    
    void accept(ExpressionVisitor& visitor) const override {
        visitor.visitUnaryExpression(*this);
    }
};
#endif /* UnaryExpression_hpp */
