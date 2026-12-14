//
//  helpers.cpp
//  miniLoupe
//
//  Created by Andre jones on 11/29/26.
//

#include "helpers.h"

string readSourceFile(const string& filePath) {
    ifstream inFile(filePath);
    
    if (!inFile.is_open()) {
        throw runtime_error("Could not open source file: " + filePath);
    }
    
    ostringstream outputStream;
    outputStream << inFile.rdbuf();
    
    cout << outputStream.str();
    return outputStream.str();
}
