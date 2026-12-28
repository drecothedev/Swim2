//
//  expressionVisitor.hpp
//  Swim2
//
//  Created by Andre jones on 12/14/26.
//

#ifndef expressionVisitor_h
#define expressionVisitor_h

#include <stdio.h>
class NumberExpression;
class BinaryExpression;
class UnaryExpression;
class GroupingExpression;
class IdentifierExpression;

/// Defines a callback for each expression type. Nodes select the callback through accept().
class ExpressionVisitor {
public:
    virtual ~ExpressionVisitor() = default;
    
    virtual void visitNumberExpression(const NumberExpression& expression) = 0;
    virtual void visitBinaryExpression(const BinaryExpression& expression) = 0;
    virtual void visitUnaryExpression(const UnaryExpression& expression) = 0;
    virtual void visitGroupingExpression(const GroupingExpression& expression) = 0;
    virtual void visitIdentifierExpression(const IdentifierExpression& expression) = 0;
};
#endif /* expressionVisitor_hpp */
