//
//  Lexer.hpp
//  miniLoupe
//
//  Created by Andre jones on 11/18/26.
//
/*
 The purpose of this class is to perform Lexical Analysis upon source code. This object should produce (contain) tokens created based upon analysis. Syntax errors should be emmited based upon miniLoupe's syntax rules.
 
 
 */

#ifndef Lexer_h
#define Lexer_h

#include <stdio.h>
#include <iostream>
#include <string>
#include <algorithm>
#include <stdexcept>

#include "token.h"
#include "literalValue.h"
#include "lexicalAnalysisError.h"
using namespace std;

inline constexpr int DEFAULT_TOKEN_COUNT = 10;

class Lexer {
private:
    string source;
    // Dynamic list of tokens constructed.
    Token* tokens;
    int start = 0;
    int current = 0;
    int line = 1;
    int tokenCount = 0;
    
    int maxSize = DEFAULT_TOKEN_COUNT;
    
    LexicalAnalysisError* errors[10];

    void trimSpaces();
public:
    Lexer();
    Lexer(const string);
    Lexer(const Lexer&);
    /// TODO: Implement destrcutor
    ~Lexer();
    Lexer& operator=(const Lexer&);
    // Scanning flow
    Token* scanCharacters();
    void scanCharacter();
    void stringHandler();
    void numberHandler();
    void identifier();

    // Character navigation and classification
    char advance();
    char peek();
    char peekNext();
    bool match(const char);
    bool isAtEnd();
    bool isDigit(const char);
    bool isAlpha(const char);
    bool isAlphaNumeric(const char);

    // Token construction and storage
    void addToken(TokenType, char);
    void addToken(TokenType, LiteralValue);
    void addToken(Token&);
    bool isAtMaxTokenCount();
    void increaseArrSize();

    // Getters
    int getStart();
    int getCurrent();
    int getLine();
    int getTokenCount();
    Token* getTokens();

    // Setters
    void setStart(const int);
    void setCurrent(const int);
    void setLine(const int);

    void dumpTokens();
    bool hasError;
    unordered_map<string, TokenType> keywords = {
        {"and",TokenType::And},
        {"if",TokenType::If},
        {"else",TokenType::Else},
        {"not",TokenType::Not},
        {"print",TokenType::Print},
        {"equals",TokenType::Equal},
        {"var", TokenType::Var},
        {"let", TokenType::Let}
    };
    
    friend ostream& operator<<(ostream&, const Lexer&);
    
};
#endif /* Lexer_hpp */
