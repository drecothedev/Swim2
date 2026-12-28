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
class PrintStatement: public Statement {
private:
    std::unique_ptr<Expression> expression;
public:
    explicit PrintStatement(std::unique_ptr<Expression> expression)
        : expression(std::move(expression)) {}
    void execute(std::ostream& output) const override {
        output << expression->evaluate() << endl;
    }
};
#endif /* printStatement_h */
