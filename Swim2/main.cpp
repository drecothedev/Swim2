//
//  main.cpp
//  Swim
//
//  Created by Andre Jones on 12/13/26.
//

#include <cstdlib>
#include <exception>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "environment.h"
#include "expression.h"
#include "lexer.h"
#include "parser.h"
#include "statement.h"
#include "ASTPrinter.h"

namespace {

std::filesystem::path sourcePath(int argumentCount, const char *arguments[]) {
    if (argumentCount > 1) {
        return arguments[1];
    }

    const std::filesystem::path workingDirectorySource = "source.txt";
    if (std::filesystem::exists(workingDirectorySource)) {
        return workingDirectorySource;
    }

    return std::filesystem::path(__FILE__).parent_path() / "source.txt";
}

std::string readSource(const std::filesystem::path& path) {
    std::ifstream input(path);
    if (!input) {
        throw std::runtime_error(
            "Unable to open source file: " + path.string()
        );
    }

    std::ostringstream contents;
    contents << input.rdbuf();

    if (input.bad()) {
        throw std::runtime_error(
            "Unable to read source file: " + path.string()
        );
    }

    return contents.str();
}

} // namespace

int main(int argumentCount, const char *arguments[]) {
    try {
        const std::filesystem::path path = sourcePath(argumentCount, arguments);
        const std::string source = readSource(path);

        Lexer lexer(source);
        const std::vector<Token>& tokens = lexer.scanCharacters();

        if (lexer.hasError) {
            std::cerr << "Lexical analysis failed." << std::endl;
            return EXIT_FAILURE;
        }

        Parser parser(tokens);

        std::vector<std::unique_ptr<Statement>> statements = parser.parse();
        Environment environment;
        for (const auto& statement : statements) {
            statement->execute(environment);
        }
        cout << "---AST---" << endl; 
        AstPrinter printer;
        for (const auto& statement : statements) {
            std::cout << printer.print(*statement) << '\n';
        }
        return EXIT_SUCCESS;
    } catch (const std::exception& error) {
        std::cerr << "Swim error: " << error.what() << std::endl;
        return EXIT_FAILURE;
    } 
}
