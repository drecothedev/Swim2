//
//  lexicalAnalysisError.hpp
//  miniLoupe
//
//  Created by Andre jones on 11/24/26.
//

#ifndef lexicalAnalysisError_h
#define lexicalAnalysisError_h
#include "error.h"
#include <stdio.h>
class LexicalAnalysisError : public Error {
private:
    string character;
    
public:
    LexicalAnalysisError(int l,string m,string c) : character(c) {
        line = l;
        message = m;
        character = c;
    }
    
    void displayError() const override {
        cout << message << "'"<< character << "'" << " at line: " << line << endl;
    }
};
#endif /* lexicalAnalysisError_h */
