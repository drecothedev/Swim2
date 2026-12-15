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

class ExpressionVisitor {
public:
    virtual ~ExpressionVisitor() = default;
    
    virtual void visitNumberExpression(const NumberExpression& expression) const = 0;
    virtual void visitBinaryExpression(const BinaryExpression& expression) const = 0;
    virtual void visitUnaryExpression(const UnaryExpression& expression) const = 0;
    virtual void visitGroupingExpression(const GroupingExpression& expression) const = 0;
};
#endif /* expressionVisitor_hpp */
