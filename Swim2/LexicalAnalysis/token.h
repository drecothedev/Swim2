//
//  token.hpp
//  Swim
//
//  Created by Andre jones on 11/18/26.
//

#ifndef token_h
#define token_h

#include <stdio.h>
#include <iostream>
#include "tokenType.h"
#include "literalValue.h"

using namespace std;


/// Records a token’s type, original text, literal category, and source line.
class Token {
private:
    TokenType type;
    string lexeme;
    LiteralValue literalValue;
    int line;
public:
    Token();
    Token(TokenType, string, LiteralValue, int);
    Token(const Token&);
    
    string getLexeme() const;
    TokenType getType() const;
    bool isLiteral();
    int getLine() const;
    
    friend ostream& operator<<(ostream&, const Token&);
};
#endif /* token_hpp */
