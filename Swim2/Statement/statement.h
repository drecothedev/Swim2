//
//  Statement.hpp
//  Swim
//
//  Created by Andre jones on 12/6/26.
//

#ifndef Statement_h
#define Statement_h
#include "statementVisitor.h"
class Expression;
class Environment;
class StatementVisitor;
/// Defines how to execute a statement and access its associated expression.
class Statement {
public:
    virtual const Expression& getExpression() const = 0;
    virtual ~Statement() = default;
    virtual void execute(Environment& environment) const = 0;
    virtual void accept(StatementVisitor& visitor) const = 0;
};
#endif /* Statement_hpp */
