//
//  Lexer.cpp
//  Swim
//
//  Created by Andre jones on 11/18/26.
//

#include "lexer.h"

Lexer::Lexer(string source) : source(std::move(source)), hasError(false) {}

const vector<Token>& Lexer::scanCharacters() {
    
    while (!isAtEnd() && hasError == 0) {
        start = current;
        scanCharacter();
    }
    
    /// TODO: Add end of file token
    tokens.emplace_back(TokenType::Eof, "EOF", LiteralValue::None, line);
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
        case ':':
            addToken(TokenType::Colon, c);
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
                /// TODO: Modify to be a list of errors within the main Swim implementation.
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
    
    return std::isdigit(static_cast<unsigned char>(c));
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
    tokens.push_back(tok);
}

void Lexer::identifier() {
    while(isAlphaNumeric(peek())) {
        advance();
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
    tokens.push_back(tok);
    if (tt == TokenType::NewLine) {
        line++;
    }
}


void Lexer::addToken(TokenType tt, LiteralValue lv) {
    Token tok(tt, source.substr(start, current - start), lv, line);
    tokens.push_back(tok);
}

void Lexer::addToken(const Token& t) {
    tokens.push_back(t);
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
    return static_cast<int>(tokens.size());
}

const vector<Token>& Lexer::getTokens() const {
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
    for (Token& token : tokens) {
        cout << "Lexeme: " << token.getLexeme() << endl;
        cout << "Is literal: " << token.isLiteral() << endl;
    }
    
    
}

ostream& operator<<(ostream& out, const Lexer& lex) {
    out << "Compiler health check: " << endl << "Start ended at: " << lex.start << endl << "Current ended at: " << lex.current << endl << "Line ended at: " << lex.line << endl;
    
    return out;
}
