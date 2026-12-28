//
//  statementVisitor.hpp
//  Swim2
//
//  Created by Andre jones on 12/27/26.
//

#ifndef statementVisitor_h
#define statementVisitor_h
class ExpressionStatement;
class PrintStatement;
class VarDeclaration;

/// Declares callbacks for print statements, standalone expressions, and variable declarations.
class StatementVisitor {
public:
    virtual ~StatementVisitor() = default;
    virtual void visitPrintStatement(const PrintStatement& statement) = 0;
    virtual void visitExpressionStatement(const ExpressionStatement& statement) = 0;
    virtual void visitVarDeclaration(const VarDeclaration& statement) = 0;
};
#endif /* statementVisitor_hpp */
