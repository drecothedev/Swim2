//
//  symbol.hpp
//  Swim2
//
//  Created by Andre jones on 12/28/26.
//

#ifndef symbol_h
#define symbol_h

#include <string>
#include "swimType.h"

enum class SwimCategory;

class Symbol {
private:
    std::string id;
    int line;
    TypeRef type;
    /// TODO: add swim category
    SwimCategory category;
    bool isMutable = false;
};

#endif /* symbol_h */
