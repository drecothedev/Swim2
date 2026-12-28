//
//  printStatement.hpp
//  Swim
//
//  Created by Andre jones on 12/6/26.
//

#ifndef printStatement_h
#define printStatement_h
#include "expression.h"
#include "statement.h"
#include <stdio.h>
/// Evaluates an expression and writes its value followed by a newline to standard output.
class PrintStatement: public Statement {
private:
    std::unique_ptr<Expression> expression;
public:
    explicit PrintStatement(std::unique_ptr<Expression> expression)
        : expression(std::move(expression)) {}
    
    void accept(StatementVisitor& visitor) const override {
        visitor.visitPrintStatement(*this);
    }
    const Expression& getExpression() const override {
        return *expression;
    }

    void execute(Environment& environment) const override {
        cout << expression->evaluate(environment) << endl;
    }
};
#endif /* printStatement_h */
