//
//  ASTPrinter.hpp
//  Swim2
//
//  Created by Andre jones on 12/14/26.
//

#ifndef ASTPrinter_h
#define ASTPrinter_h

#include <stdio.h>
#include <sstream>
#include "expressionVisitor.h"
#include "expression.h"
#include "printStatement.h"
#include "expressionStatement.h"
/// Visits an expression tree and renders it in parenthesized prefix notation.
/// The group marker preserves explicit parentheses from the source.
class AstPrinter : public ExpressionVisitor, StatementVisitor {
private:
    ostringstream output;
public:
    AstPrinter();
    // Overload based on whether print is being used on expression or statement
    string print(const Expression&);
    string print(const Statement&);
    
    // Expression Visitors
    void visitNumberExpression(const NumberExpression&) override;
    void visitBinaryExpression(const BinaryExpression& expression) override;
    void visitUnaryExpression(const UnaryExpression& expression) override;
    void visitGroupingExpression(const GroupingExpression& expression) override;
    void visitIdentifierExpression(const IdentifierExpression& expression) override;
    
    // Statements
    void visitStatement(const Statement&);
    void visitPrintStatement(const PrintStatement&) override ;
    void visitExpressionStatement(const ExpressionStatement&) override;
    void visitVarDeclaration(const VarDeclaration&) override;
    
    // Results
    void dump();
};
#endif /* ASTPrinter_hpp */
