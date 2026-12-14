//
//  token.cpp
//  miniLoupe
//
//  Created by Andre jones on 11/18/26.
//

#include "token.h"

/* Shouldn't be called unless absolutely need to. Tokens should be initialized with values using the parameterized constructors.
 */
Token::Token() {
    type = TokenType::Start;
    lexeme = "";
    literalValue = LiteralValue::None;
    line = 0;
}

Token::Token(TokenType tt, string lex, LiteralValue lv, int lin) {
    type = tt;
    lexeme = lex;
    literalValue = lv;
    line = lin;
}

Token::Token(const Token& t) {
    type = t.type;
    lexeme = t.lexeme;
    literalValue = t.literalValue;
    line = t.line;
}

string Token::getLexeme() const {
    return lexeme;
}

TokenType Token::getType() const {
    return type;
}

int Token::getLine() const  {
    return line;
}

bool Token::isLiteral() {
    return literalValue != LiteralValue::None;
}

ostream& operator<<(ostream& out, const Token& t) {
    out << "Token: " << t.lexeme << endl;
    out << "Literal type: " << t.literalValue << endl;
    return out;
}
