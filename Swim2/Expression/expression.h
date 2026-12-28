//
//  Expression.hpp
//  Swim
//
//  Created by Andre jones on 11/23/26.
//

#ifndef Expression_h
#define Expression_h
#include <iostream>
#include <stdio.h>
#include <memory>
#include <utility>
#include "expressionVisitor.h"
#include "environment.h"

using namespace std;
/// Defines how an expression evaluates to a number and dispatches to a visitor.
class Expression {
public:
    virtual ~Expression() = default;
    virtual double evaluate(Environment&) const = 0;
    virtual void accept(ExpressionVisitor&) const = 0;
};
#endif /* Expression_hpp */
