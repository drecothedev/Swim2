//
//  parser.cpp
//  Swim
//
//  Created by Andre jones on 11/25/26.
//

#include "parser.h"
#include "identifierExpression.h"

Parser::Parser(vector<Token> tokens) : tokens(std::move(tokens)) {}

/// TODO: Fix parse method
vector<unique_ptr<Statement>> Parser::parse() {
    vector<unique_ptr<Statement>> statements;

    while (check(TokenType::Semi) ||
           check(TokenType::NewLine)) {
        advance();
    }

    while (!isAtEnd()) {
        statements.push_back(statement());

        if (!isAtEnd() &&
            !check(TokenType::Semi) &&
            !check(TokenType::NewLine)) {
            throw errorAt(
                peek(),
                "Expected ';' or a newline after statement."
            );
        }

        while (check(TokenType::Semi) ||
               check(TokenType::NewLine)) {
            advance();
        }
    }

    return statements;
}

unique_ptr<Statement> Parser::statement() {
    if (check(TokenType::Var)) {
        advance();
        return varDeclaration();
    }
    if (check(TokenType::Print)) {
        advance();
        return printStatement();
    }
    return expressionStatement();
}

unique_ptr<Statement> Parser::varDeclaration() {
    Token name = consume(TokenType::Identifier, "Expected a variable name.");
    if (check(TokenType::Colon)) {
        advance();
        consume(TokenType::Identifier, "Expected a type name after ':'.");
    }
    consume(TokenType::Equal, "Expected '=' before the variable initializer.");
    auto initializer = expression();
    
    return make_unique<VarDeclaration>(name.getLexeme(), std::move(initializer));
}

unique_ptr<Statement> Parser::printStatement() {
    if (peek().getType() == TokenType::LeftParent) {
        consume(TokenType::LeftParent, "Expects a '(' after keyword: print");
        auto expression = this->expression();
        consume(TokenType::RightParent, "Expects a ')' to close print statement.");
        return make_unique<PrintStatement>(std::move(expression));
    } else {
        throw runtime_error("Error. Expects a '(' after keyword: print");
    }
}

unique_ptr<Statement> Parser::expressionStatement() {
    auto expression = this->expression();
    return make_unique<ExpressionStatement>(std::move(expression));
}

unique_ptr<Expression> Parser::expression() {
    return term();
}

unique_ptr<Expression> Parser::term() {
    auto left = factor();
    // Checks if the current token is a plus or minus operator
    while(check(TokenType::Plus) || check(TokenType::Minus)) {
        Token op = advance();
        auto right = factor();
        left = make_unique<BinaryExpression>(std::move(left), std::move(op), std::move(right));
    }
    return left;
}

unique_ptr<Expression> Parser::factor() {
    auto left = unary();
    while (check(TokenType::Star) || check(TokenType::Slash)) {
        Token op = advance();
        auto right = unary();
        left = make_unique<BinaryExpression>(std::move(left), std::move(op), std::move(right));
        
    }
    return left;
}

unique_ptr<Expression> Parser::unary() {
    if (check(TokenType::Minus) || check(TokenType::Bang)) {
        Token op = advance();
        auto right = unary();
        return make_unique<UnaryExpression>(std::move(right), op.getLexeme());
    }
    return primary();
}

unique_ptr<Expression> Parser::primary() {
    if (check(TokenType::Identifier)) {
        return make_unique<IdentifierExpression>(advance().getLexeme());
    }
    if (peek().getType() == TokenType::LeftParent) {
        advance();
        auto inner = expression();
        
        consume(TokenType::RightParent, "Error. Expected ')'. at line: ");
        
        return make_unique<GroupingExpression>(std::move(inner)); 
    }
    double value = stod(consume(TokenType::Number, "Error. Expected an expression, instead found: " + peek().getLexeme()).getLexeme());
    
    return make_unique<NumberExpression>(value);
}


unique_ptr<Expression> Parser::binaryExpression() {
    auto lhs = expression();
    Token op = advance();
    auto rhs = expression();
    auto binaryExpression = make_unique<BinaryExpression>(std::move(lhs), std::move(op), std::move(rhs));
    return binaryExpression;
}

bool Parser::check(TokenType tt) {
    
    if (!isAtEnd() && peek().getType() == tt) {
        return true;
    }
    return false; 
}

bool Parser::isAtEnd() {
    if (tokens.empty()) {
        throw runtime_error("No source provided.");
        return true;
    }
    return current < tokens.size() && peek().getType() == TokenType::Eof;
}

Token Parser::peek() {
    if (current < tokens.size()) {
        return tokens[current];
    }
    Token defaultToken;
    return defaultToken;
}

Token Parser::advance() {

    if (isAtEnd()) {
        cout << "Advance stopped. end reached." << endl; 
        return Token();
    }
    current++;
    return previous();
}

Token Parser::previous() {
    if (current > 0) {
        return tokens[current-1];
    }
    Token defaultTok;
    return defaultTok;
}

Token Parser::next() {
    if (current < tokens.size()) {
        return peek();
    }
    Token defTok;
    return defTok;
}

Token Parser::consume(TokenType tt, string message) {
    if (check(tt)) {
        return advance();
    }
    throw errorAt(peek(), message);
}

void Parser::addTokens(const vector<Token>& newTokens) {
    tokens.insert(tokens.end(), newTokens.begin(), newTokens.end());
}

void Parser::addTokens(vector<Token>&& newTokens) {
    if (tokens.empty()) {
        tokens = std::move(newTokens);
        current = 0;
        return;
    }

    tokens.insert(
        tokens.end(),
        make_move_iterator(newTokens.begin()),
        make_move_iterator(newTokens.end())
    );
}

void Parser::addToken(Token t) {
    tokens.push_back(std::move(t));
}

Token Parser::getCurrent() {
    return tokens[current]; 
}

ostream& operator<<(ostream& out, const Parser& p) {
    out << "Tokens Collected: " << endl;
    for (const Token& token : p.tokens) {
        out << token << endl;
    }
    return out;
}

runtime_error Parser::errorAt(const Token& tok, const string& message) {
    return runtime_error(
            "Line " + to_string(tok.getLine()) +
            ": syntax error: " + message
        );
}
