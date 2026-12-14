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
    
    void trimSpaces();
    
    bool hasError;
    LexicalAnalysisError* errors[10];
public:
    Lexer();
    Lexer(const string);
    Lexer(const Lexer&);
    /// TODO: Implement destrcutor
    ~Lexer();
    Lexer& operator=(const Lexer&);
    // Getters
    int getStart();
    int getCurrent();
    int getLine();
    
    // Setters
    void setStart(const int);
    void setCurrent(const int);
    void setLine(const int);
    
    // Helper Methods
    
    Token* scanCharacters();
    bool isAtEnd();
    
    void scanCharacter();
    
    char advance();
    bool isAtMaxTokenCount();
    
    // For single character tokens
    void addToken(TokenType, char);
    
    // Overload if literal value is found.
    void addToken(TokenType, LiteralValue);
   // Overload function to add whole token if already initialized.
    void addToken(Token&);
    char peek();
    
    void stringHandler();
    bool isDigit(const char);
    void numberHandler();
    char peekNext();
    void identifier();
    bool isAlphaNumeric(const char);
    bool isAlpha(const char);
    // Passes in an expected value
    bool match(const char);
    
    void dumpTokens();
    
    // Increase array size
    void increaseArrSize();
    
    unordered_map<string, TokenType> keywords = {
        {"and",TokenType::And},
        {"if",TokenType::If},
        {"else",TokenType::Else},
        {"not",TokenType::Not},
        {"print",TokenType::Print},
        {"equals",TokenType::Equal},
        {"var", TokenType::Var}
    };
    
    friend ostream& operator<<(ostream&, const Lexer&);
    
};
#endif /* Lexer_hpp */
