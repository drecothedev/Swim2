//
//  symbolTable.hpp
//  Swim2
//
//  Created by Andre jones on 12/30/26.
//

#ifndef symbolTable_h
#define symbolTable_h

#include <stdio.h>
#include <iostream>
#include <memory>
#include <vector>
#include "tableEntry.h"
class SymbolTable {
private:
    std::vector<TableEntry> symbols;
public:
    SymbolTable();
    const std::vector<TableEntry>& getSymbols() const;
};
#endif /* symbolTable_hpp */
