//
//  Expression.hpp
//  Swim
//
//  Created by Andre jones on 11/23/26.
//
/*
 This objective of this class is properly enforce Swim's semantics and evaluate expressions. The parser will use the Recursive Descent method to properly evalute expressions and enforce prescedence. This will act as the abstract base class. Binary expressions, unary expressions, number expressions, and more will ulitmately inherit from this class.
 */

#ifndef Expression_h
#define Expression_h
#include <iostream>
#include <stdio.h>
#include <memory>
#include <utility>
#include "expressionVisitor.h"

using namespace std;
class Expression {
public:
    virtual ~Expression() = default;
    virtual double evaluate() const = 0;
    virtual void accept(ExpressionVisitor&) const = 0;
};
#endif /* Expression_hpp */
