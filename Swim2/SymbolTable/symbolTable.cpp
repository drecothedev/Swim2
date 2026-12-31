//
//  symbolTable.cpp
//  Swim2
//
//  Created by Andre jones on 12/30/26.
//

#include "symbolTable.h"

SymbolTable::SymbolTable() {
}
const std::vector<TableEntry>& SymbolTable::getSymbols() const {
    return symbols;
}
