//
//  tableEntry.hpp
//  Swim2
//
//  Created by Andre jones on 12/30/26.
//

#ifndef tableEntry_h
#define tableEntry_h

#include <memory>
#include <string>
#include "swimType.h"
class TableEntry {
private:
    std::string name;
    TypeRef type;
    int lineOfDeclaration = -1;
    int dimensions = 0;
    /// TODO: check if there is a better way to mark something nil or non existent
    int lineOfUsage = -1;
    // represents the amount of bits allocated for entry
    int size = 0;
    std::unique_ptr<TableEntry> tableEntry;
public:
    const std::string& getName() const;
    void setName(std::string value);

    TypeRef getType() const;
    void setType(TypeRef value);

    int getLineOfDeclaration() const;
    void setLineOfDeclaration(int value);

    int getDimensions() const;
    void setDimensions(int value);

    int getLineOfUsage() const;
    void setLineOfUsage(int value);

    int getSize() const;
    void setSize(int value);

    TableEntry* getTableEntry();
    const TableEntry* getTableEntry() const;
    void setTableEntry(std::unique_ptr<TableEntry> value);
};
#endif /* tableEntry_hpp */
