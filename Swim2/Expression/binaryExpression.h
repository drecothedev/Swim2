//
//  binaryExpression.hpp
//  Swim
//
//  Created by Andre jones on 11/24/26.
//

#ifndef binaryExpression_h
#define binaryExpression_h

#include <stdio.h>
#include "expression.h"
#include "token.h"

/// Owns two operands and the operator token. Evaluates both operands before applying the arithmetic operator.
class BinaryExpression : public Expression {
private:
    unique_ptr<Expression> lhs;
    unique_ptr<Expression> rhs;
    Token op;
public:
    explicit BinaryExpression(unique_ptr<Expression> lhs, Token op, unique_ptr<Expression> rhs) :  lhs(std::move(lhs)),
        op(std::move(op)),
        rhs(std::move(rhs))
    {}
    
    double evaluate(Environment& environment) const override {
        double left = lhs->evaluate(environment);
        double right = rhs->evaluate(environment);
        
        if (op.getType() == TokenType::Plus) { return left + right; }
        if (op.getType() == TokenType::Minus) { return left - right; }
        if (op.getType() == TokenType::Star) { return left * right; }
        if (op.getType() == TokenType::Slash) { return left / right; }
        return -10000000000000;
    }
    
    void accept(ExpressionVisitor& visitor) const override {
        visitor.visitBinaryExpression(*this);
    }
    
    const Expression& getLhs() const {
        return *lhs;
    }
    
    const Expression& getRhs() const {
        return *rhs;
    }
    
    const  Token getOperator() const {
        return op;
    }
};
#endif /* binaryExpression_hpp */
