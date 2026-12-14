//
//  Lexer.cpp
//  miniLoupe
//
//  Created by Andre jones on 11/18/26.
//

#include "lexer.h"

Lexer::Lexer() {
    source = "";
    tokens = new Token[maxSize];
    tokenCount = 0;
    hasError = false;
}
Lexer::Lexer(const string s) {
    source = s;
    tokens = new Token[maxSize];
    tokenCount = 0;
    hasError = false;
}
Lexer::Lexer(const Lexer& l) {
    source = l.source;
    start = l.start;
    tokenCount = l.tokenCount;
    current = l.current;
    line = l.line;
    maxSize = l.maxSize;
    tokens = new Token[maxSize];
    for (int i = 0; i < tokenCount; i++) {
        tokens[i] = l.tokens[i];
    }
    hasError = l.hasError;
}

Lexer& Lexer::operator=(const Lexer& lex) {
    Lexer tmp = lex;
    swap(source, tmp.source);
    swap(tokens, tmp.tokens);
    swap(start, tmp.start);
    swap(current, tmp.current);
    swap(line, tmp.line);
    swap(tokenCount, tmp.tokenCount);
    swap(maxSize, tmp.maxSize);
    swap(hasError, tmp.hasError); 
    return *this; 
}

Lexer::~Lexer() {
    delete []tokens;
}

Token* Lexer::scanCharacters() {
    
    while (!isAtEnd() && hasError == 0) {
        if (isAtMaxTokenCount()) {
            increaseArrSize();
        }
        start = current;
        scanCharacter();
    }
    
    /// TODO: Add end of file token
    if (tokenCount >= maxSize) {
        increaseArrSize();
    }
    tokens[tokenCount] = Token(TokenType::Eof, "EOF", LiteralValue::None, line);
    tokenCount++;
    return tokens;
}

void Lexer::scanCharacter() {
    char c = advance();
    switch (c) {
        case '(':
            addToken(TokenType::LeftParent, c);
            break; 
        case ')':
            addToken(TokenType::RightParent, c);
            break;
        case '*':
            addToken(TokenType::Star, c);
            break;
        case '+':
            addToken(TokenType::Plus, c);
            break;
        case '-':
            addToken(TokenType::Minus, c);
            break;
        case '/':
            addToken(TokenType::Slash, c);
            break;
        case ' ':
            break;
        case ';':
            addToken(TokenType::Semi, c);
            break;
        case '\t':
            break;
        case '\r':
            break;
        case '=':
            if (match('=')) {
                addToken(TokenType::EqualEqual, c);
                break;
            }
            addToken(TokenType::Equal, c);
            break;
        case '\n':
            addToken(TokenType::NewLine, c);
            break;
        default:
            if (isDigit(c)) {
                numberHandler();
                break;
            } else if (isAlpha(c)) {
                identifier();
                break;
            } else {
                /// TODO: Modify to be a list of errors within the main miniLoupe implementation.
                hasError = 1;
                throw(runtime_error("unrecognized character: " + string(1,c) + " at line: " + to_string(line)));
                break;
            }
            break;
    }
}

char Lexer::advance() {
    current++;
    return source[current - 1];
}

bool Lexer::isDigit(const char c) {
    
    return std::isdigit(c);
}

void Lexer::numberHandler() {
    while (isDigit(peek())) {
        advance();
    }
    
    // Check for fractional part
    if (peek() == '.' && isDigit(peekNext())) {
        advance();
        while (isDigit(peek())) {
            advance();
        }
    }
    /// TODO: Return substring
    Token tok(TokenType::Number, source.substr(start,current - start), LiteralValue::Number, line);
    tokens[tokenCount] = tok;
    tokenCount++;
}

void Lexer::identifier() {
    while(isAlphaNumeric(peek())) {
        advance();
    }
    if (isAtMaxTokenCount()) {
        increaseArrSize();
    }
    
    string text =  source.substr(start,current - start);
    bool isKeyword = keywords.contains(text);
    if (isKeyword) {
        Token tmp(keywords[text], text, LiteralValue::None, line);
        addToken(tmp);
        return;
    }
    
    addToken(TokenType::Identifier, LiteralValue::None);
}

char Lexer::peek() {
    if (isAtEnd()) { return '\0'; }
    return source[current];
}

char Lexer::peekNext() {
    if (current + 1 >= std::size(source)) {
        return '\0';
    }
    char next = source[current + 1];
    return next;
}

bool Lexer::match(const char c) {
    if (isAtEnd()) { return false; }
    
    if (source[current] != c) {
        return false;
    }
    
    current++;
    return true;
}

bool Lexer::isAtEnd() {
    return current >= size(source);
}

bool Lexer::isAlpha(const char c) {
    return (c >= 'a' && c <= 'z') ||
    (c >= 'A' && c <= 'Z') ||
    c == '_';
}

bool Lexer::isAlphaNumeric(const char c) {
    return isAlpha(c) || isDigit(c);
}

void Lexer::addToken(TokenType tt, char c) {
    
    string currentCharAsString(1,c);
    Token tok(tt,currentCharAsString, LiteralValue::None, line);
    tokens[tokenCount] = tok;
    tokenCount++;
    if (tt == TokenType::NewLine) {
        line++;
    }
}


void Lexer::addToken(TokenType tt, LiteralValue lv) {
    Token tok(tt, source.substr(start, current - start), lv, line);
    tokens[tokenCount] = tok;
    tokenCount++;
}

void Lexer::addToken(Token& t) {
    tokens[tokenCount] = t;
    tokenCount++;
}

void Lexer::increaseArrSize() {
    maxSize = maxSize * 2;
    Token* tmp = new Token[maxSize];
    for (int i = 0; i < tokenCount; i++) {
        tmp[i] = tokens[i];
    }
    delete []tokens;
    tokens = tmp;
}

bool Lexer::isAtMaxTokenCount() {
    return tokenCount >= maxSize;
}

void Lexer::trimSpaces() {
    source.erase(std::remove(source.begin(), source.end(), ' '), source.end());
    cout << source << endl;
}

int Lexer::getStart() {
    return start;
}

int Lexer::getCurrent() {
    return current;
}

int Lexer::getLine() {
    return line;
}

int Lexer::getTokenCount() {
    return tokenCount;
}

Token* Lexer::getTokens() {
    return tokens;
}

void Lexer::setStart(const int s) {
    start = s;
}

void Lexer::setCurrent(const int c) {
    current = c;
}

void Lexer::setLine(const int l) {
    line = l;
}


void Lexer::dumpTokens() {
    for (int i = 0; i < tokenCount; i++) {
        cout << "Lexeme: " << tokens[i].getLexeme() << endl;
        cout << "Is literal: " << tokens[i].isLiteral() << endl;
    }
    
    
}

ostream& operator<<(ostream& out, const Lexer& lex) {
    out << "Compiler health check: " << endl << "Start ended at: " << lex.start << endl << "Current ended at: " << lex.current << endl << "Line ended at: " << lex.line << endl;
    
    return out;
}
