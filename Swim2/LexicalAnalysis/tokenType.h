//
//  tokenType.hpp
//  Swim
//
//  Created by Andre jones on 11/18/26.
//

#ifndef tokenType_h
#define tokenType_h

#include <stdio.h>
/// Identifies the kind of token recognized by the lexer and consumed by the parser.
enum class TokenType {
    And,
    If,
    Identifier,
    Star,
    Slash,
    Minus,
    Plus,
    Else,
    Not,
    Print,
    EqualEqual,
    Equal,
    LeftParent,
    RightParent,
    LeftBrace,
    RightBrace,
    Comma,
    Dot,
    Var,
    Let,
    Number,
    String,
    Boolean,
    NewLine,
    Semi,
    Colon,
    Bang,
    // Should only be used when creating a default Token object.
    Start,
    Eof
};
#endif /* tokenType_hpp */
