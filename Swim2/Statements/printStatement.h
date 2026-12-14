//
//  printStatement.hpp
//  miniLoupe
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
    std::unique_ptr<Expression> e;
public:
    explicit PrintStatement(std::unique_ptr<Expression> e) : e(std::move(e)) {}
    void execute() const override {
        cout << e->evaluate() << endl;
    }
};
#endif /* printStatement_h */
