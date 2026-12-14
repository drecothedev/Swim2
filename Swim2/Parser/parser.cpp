//
//  parser.cpp
//  miniLoupe
//
//  Created by Andre jones on 11/25/26.
//

#include "parser.h"

Parser::Parser() {
    current = 0;
    currentArrSize = 0;
    maxSize = PARSER_DEFAULT_SIZE;
    tokens = new Token[PARSER_DEFAULT_SIZE];
}


Parser::Parser(const Parser& p) {
    current = p.current;
    currentArrSize = p.currentArrSize;
    maxSize = p.maxSize;
    tokens = new Token[maxSize];
    for (int i = 0; i < currentArrSize; i++) {
        tokens[i] = p.tokens[i];
    }
}

Parser& Parser::operator=(const Parser& p) {
    Parser tmp(p);
    swap(current, tmp.current);
    swap(currentArrSize,tmp.currentArrSize);
    swap(maxSize, tmp.maxSize);
    swap(tokens,tmp.tokens);
    
    return *this;
}

Parser::~Parser() {
    delete []tokens;
}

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
    consume(TokenType::Equal, "Expects an '=' after var identifier.");
    auto initializer = expression();
    
    return make_unique<VarDeclaration>(name.getLexeme(), std::move(initializer));
}

unique_ptr<Statement> Parser::printStatement() {
    if (peek().getType() == TokenType::LeftParent) {
        consume(TokenType::LeftParent, "Expects a '(' after keyword: print");
        auto e = expression();
        consume(TokenType::RightParent, "Expects a ')' to close print statement.");
        return make_unique<PrintStatement>(std::move(e));
    } else {
        throw runtime_error("Error. Expects a '(' after keyword: print");
    }
}

unique_ptr<Statement> Parser::expressionStatement() {
    auto e = expression();
    return make_unique<ExpressionStatement>(std::move(e));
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
        left = make_unique<BinaryExpr>(std::move(left), op, std::move(right));
    }
    return left;
}

unique_ptr<Expression> Parser::factor() {
    auto left = unary();
    while (check(TokenType::Star) || check(TokenType::Slash)) {
        Token op = advance();
        auto right = unary();
        left = make_unique<BinaryExpr>(std::move(left), op, std::move(right));
        
    }
    return left;
}

unique_ptr<Expression> Parser::unary() {
    if (check(TokenType::Minus) || check(TokenType::Bang)) {
        Token op = advance();
        auto right = unary();
        return make_unique<UnaryExpr>(std::move(right));
    }
    return primary();
}

unique_ptr<Expression> Parser::primary() {
    if (peek().getType() == TokenType::LeftParent) {
        advance();
        auto inner = expression();
        
        consume(TokenType::RightParent, "Error. Expected ')'. at line: ");
        
        return make_unique<GroupingExpr>(std::move(inner)); 
    }
    double value = stod(consume(TokenType::Number, "Error. Expected a number, instead found: " + peek().getLexeme()).getLexeme());
    
    return make_unique<NumberExpr>(value);
}


unique_ptr<Expression> Parser::binaryExpression() {
    auto lhs = expression();
    Token op = advance();
    auto rhs = expression();
    auto binaryExpr = make_unique<BinaryExpr>(std::move(lhs), op, std::move(rhs));
    return binaryExpr;
}

bool Parser::check(TokenType tt) {
    
    if (!isAtEnd() && peek().getType() == tt) {
        return true;
    }
    return false; 
}

bool Parser::isAtEnd() {
    if (currentArrSize < 1) {
        throw runtime_error("No source provided.");
        return true;
    }
    return (peek().getType() == TokenType::Eof) && (current < currentArrSize);
}

Token Parser::peek() {
    if (current < currentArrSize) {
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
    if (current < currentArrSize) {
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

void Parser::addTokens(Token* t, int tokenCount) {
    for (int i = 0; i < tokenCount; i++) {
        addToken(t[i]);
    }
}

void Parser::addToken(Token t) {
    if (isAtMaxTokenCount()) {
        increaseArrSize();
    }
    
    tokens[currentArrSize] = t;
    currentArrSize++;
}

void Parser::increaseArrSize() {
    maxSize = maxSize * 2;
    Token* tmp = new Token[maxSize];
    for (int i = 0; i < currentArrSize; i++) {
        tmp[i] = tokens[i];
    }
    delete []tokens;
    tokens = tmp;
}

bool Parser::isAtMaxTokenCount() {
    return currentArrSize >= maxSize;
}

Token Parser::getCurrent() {
    return tokens[current]; 
}

ostream& operator<<(ostream& out, const Parser& p) {
    out << "Tokens Collected: " << endl;
    for (int i = 0; i < p.currentArrSize; i++) {
        out << p.tokens[i] << endl;
    }
    return out;
}

runtime_error Parser::errorAt(const Token& tok, const string& message) {
    return runtime_error(
            "Line " + to_string(tok.getLine()) +
            ": syntax error: " + message
        );
}
