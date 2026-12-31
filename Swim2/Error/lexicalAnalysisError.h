//
//  lexicalAnalysisError.hpp
//  Swim
//
//  Created by Andre jones on 11/24/26.
//

#ifndef lexicalAnalysisError_h
#define lexicalAnalysisError_h
#include "error.h"
#include <stdio.h>
#include <utility>
/// Reports an unexpected character with its diagnostic message and source line.
class LexicalAnalysisError : public Error {
private:
    string character;
    
public:
    LexicalAnalysisError(int l,string m,string c) : character(std::move(c)) {
        line = l;
        message = std::move(m);
    }
    
    void displayError() const override {
        cout << message << "'"<< character << "'" << " at line: " << line << endl;
    }
};
#endif /* lexicalAnalysisError_h */
