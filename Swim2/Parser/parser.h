//
//  parser.hpp
//  Swim
//
//  Created by Andre jones on 11/25/26.
//
/*
 The Parser organizes the tokens produced by lexical analysis into an
 abstract syntax tree (AST). The tree can then be evaluated separately.

 This parser uses recursive descent: each grammar method recognizes one
 kind of expression, consumes its tokens, and returns a tree representing
 that expression. All methods share the same token cursor.

 The grammar methods follow this call order:

 parse -> statement -> varDeclaration -> printStatement -> expressionStatement -> expression -> term -> factor -> unary -> primary

 term handles addition and subtraction.
 factor handles multiplication and division.
 unary handles leading minus signs.
 primary handles numbers and parenthesized expressions.

 This structure enforces operator precedence. For example, 2 + 3 * 5
 should produce 17 rather than the 25 produced by grouping it as
 (2 + 3) * 5.

 To parse this input, expression() calls term(), which first calls
 factor() to obtain its left operand. The calls continue through unary()
 to primary(), which consumes 2 and returns a NumberExpression.

 As these calls return, factor() sees that the next token is + rather
 than * or /, so it returns the number expression unchanged.

 term() then consumes + and calls factor() for the right operand.
 That factor() call constructs a BinaryExpression representing 3 * 5.
 Finally, term() constructs an addition node whose left child is 2 and
 whose right child is the multiplication subtree.

 Each operand is stored through the Expression base type, allowing it
 to represent a number or a larger expression tree.

 For parentheses, primary() consumes the opening parenthesis, calls
 expression() to parse the contents, requires a closing parenthesis,
 and returns a GroupingExpression containing the inner tree.

 Parsing constructs the tree. Evaluation later walks the tree to
 calculate its result.
*/

#ifndef parser_h
#define parser_h

#include <stdexcept>
#include <stdio.h>
#include <vector>
#include "token.h"
#include "error.h"
#include "expression.h"
#include "numberExpression.h"
#include "binaryExpression.h"
#include "groupingExpression.h"
#include "unaryExpression.h"
#include "statement.h"
#include "printStatement.h"
#include "expressionStatement.h"
#include "varDeclaration.h"

using namespace std;

/// Uses recursive descent to build statements and expression trees from tokens while respecting operator precedence.
class Parser {
private:
    // The current index
    size_t current = 0;
    vector<Token> tokens;

    void addToken(Token);
public:
    Parser() = default;
    explicit Parser(vector<Token> tokens);
    Parser(const Parser&) = default;
    Parser(Parser&&) noexcept = default;
    ~Parser() = default;
    Parser& operator=(const Parser&) = default;
    Parser& operator=(Parser&&) noexcept = default;
    
    // Entry points
    /// TODO: declare parse with uniquePtr<Expression>
    vector<unique_ptr<Statement>> parse();
    
    unique_ptr<Expression> expression();
    unique_ptr<Expression> term();
    unique_ptr<Expression> factor();
    unique_ptr<Expression> unary();
    unique_ptr<Expression> primary();
    unique_ptr<Expression> binaryExpression();
    unique_ptr<Expression> grouping();
    
    unique_ptr<Statement> expressionStatement();
    unique_ptr<Statement> statement();
    unique_ptr<Statement> printStatement();
    unique_ptr<Statement> varDeclaration(); 

    

    // Initial token adding
    void addTokens(const vector<Token>& tokens);
    void addTokens(vector<Token>&& tokens);
    
    // Helpers:
    
    // returns if current token matches paramters token type
    bool check(TokenType);
    bool isAtEnd();
    // Return the current token
    Token peek();
    // Advances to the next token
    Token advance();
    // Return the previous token
    Token previous();
    // Return next token
    Token next();
    
    // consume token. if token is not expected return an error with the message passed in.
    // (expectedTokenType, message)
    // A stricter version of advance. So only advance if the expected token type is found.
    Token consume(TokenType, string);

    // Getters and setters if needed
    string getLexeme(double);
    Token getCurrent();
    
    friend ostream& operator<<(ostream&,const Parser&);
    
    runtime_error errorAt(const Token& token, const string& message);
    
};
#endif /* parser_h */
