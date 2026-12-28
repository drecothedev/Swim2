//
//  literalValue.hpp
//  Swim
//
//  Created by Andre jones on 11/18/26.
//

#ifndef literalValue_h
#define literalValue_h

#include <stdio.h>
/// Classifies a token as a number, string, boolean, or nonliteral.
enum LiteralValue {
    Number,
    String,
    Boolean,
    None
};
#endif /* literalValue_hpp */
