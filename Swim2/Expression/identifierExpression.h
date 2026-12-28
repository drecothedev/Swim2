//
//  identifierExpression.hpp
//  Swim2
//
//  Created by Andre jones on 12/28/26.
//

#ifndef identifierExpression_hpp
#define identifierExpression_hpp

#include <stdexcept>
#include "expression.h"

class IdentifierExpression : public Expression {
private:
    string name;
public:
    explicit IdentifierExpression(string name) : name(std::move(name)) {}

    const string& getName() const {
        return name;
    }

    double evaluate(Environment& environment) const override {
        if (!environment.contains(name)) {
            throw runtime_error("Undefined variable '" + name + "'.");
        }
        return environment.get(name);
    }

    void accept(ExpressionVisitor& visitor) const override {
        visitor.visitIdentifierExpression(*this);
    }
};
#endif /* identifierExpression_hpp */
