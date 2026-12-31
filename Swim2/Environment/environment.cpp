//
//  environment.cpp
//  Swim
//
//  Created by Andre jones on 12/9/26.
//

#include "environment.h"
#include <utility>

void Environment::define(string name, double value) {
    variables[std::move(name)] = value;
}

double Environment::get(string name) {
    return variables.at(name);
}

bool Environment::contains(string name) {
    return variables.find(name) != variables.end();
}

