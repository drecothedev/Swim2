//
//  ASTPrinter.cpp
//  Swim2
//
//  Created by Andre jones on 12/14/26.
//

#include "ASTPrinter.h"
#include "numberExpression.h"
#include "binaryExpression.h"
#include "unaryExpression.h"
#include "groupingExpression.h"
#include "statementVisitor.h"
#include "varDeclaration.h"
#include "identifierExpression.h"

AstPrinter::AstPrinter() {
    
}

string AstPrinter::print(const Statement& statement) {
    output.str("");
    output.clear();
    statement.accept(*this);
    return output.str();
}

string AstPrinter::print(const Expression& expression) {
    output.str("");
    output.clear();
    expression.accept(*this);
    return output.str();
}

void AstPrinter::visitNumberExpression(const NumberExpression& expression) {
    output << expression.getValue();
}

void AstPrinter::visitUnaryExpression(const UnaryExpression& expression) {
    output << "(" << expression.getOperator() << " ";
    expression.getOperand().accept(*this);
    output << ")";
}

void AstPrinter::visitBinaryExpression(const BinaryExpression& expression) {
    output << "(";
    output << expression.getOperator().getLexeme();
    output << " ";
    
    // Get the lhs expression and accept this printer as its visitor
    expression.getLhs().accept(*this);
    
    output << " ";
    expression.getRhs().accept(*this);
    
    output << ")";
    
}

void AstPrinter::visitGroupingExpression(const GroupingExpression& expression) {
    output << "(group ";
    expression.getExpression().accept(*this);
    output << ")";
}

void AstPrinter::visitPrintStatement(const PrintStatement& statement) {
    output << "PRINT (";
    statement.getExpression().accept(*this);
    output << ")";
}

void AstPrinter::visitVarDeclaration(const VarDeclaration& statement) {
    output << "VAR: " << statement.getName() << " = ";
    statement.getExpression().accept(*this);
}

void AstPrinter::visitExpressionStatement(const ExpressionStatement& statement) {
    statement.getExpression().accept(*this);
}

void AstPrinter::visitIdentifierExpression(const IdentifierExpression& expression) {
    output << expression.getName();
}

void AstPrinter::dump() {
    cout << output.str() << endl;
}





