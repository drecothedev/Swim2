//
//  tableEntry.cpp
//  Swim2
//
//  Created by Andre jones on 12/30/26.
//

#include "tableEntry.h"
#include <utility>

const std::string& TableEntry::getName() const {
    return name;
}

void TableEntry::setName(std::string value) {
    name = std::move(value);
}

TypeRef TableEntry::getType() const {
    return type;
}

void TableEntry::setType(TypeRef value) {
    type = std::move(value);
}

int TableEntry::getLineOfDeclaration() const {
    return lineOfDeclaration;
}

void TableEntry::setLineOfDeclaration(int value) {
    lineOfDeclaration = value;
}

int TableEntry::getDimensions() const {
    return dimensions;
}

void TableEntry::setDimensions(int value) {
    dimensions = value;
}

int TableEntry::getLineOfUsage() const {
    return lineOfUsage;
}

void TableEntry::setLineOfUsage(int value) {
    lineOfUsage = value;
}

int TableEntry::getSize() const {
    return size;
}

void TableEntry::setSize(int value) {
    size = value;
}

TableEntry* TableEntry::getTableEntry() {
    return tableEntry.get();
}

const TableEntry* TableEntry::getTableEntry() const {
    return tableEntry.get();
}

void TableEntry::setTableEntry(std::unique_ptr<TableEntry> value) {
    tableEntry = std::move(value);
}
