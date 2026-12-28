#include "runner.h"
#include "lexer.h"
#include "parser.h"
#include <sstream>

RunResult run(const std::string& source) {
    std::ostringstream output;
    try {
        Lexer lexer(source);
        const auto& tokens = lexer.scanCharacters();
        if (lexer.hasError) return {"", "Lexical analysis failed."};

#ifdef __EMSCRIPTEN__
        // Bound recursive descent, evaluation and tree destruction, including
        // left-deep binary chains. Separators reset the per-statement budget.
        size_t count = 0;
        for (const auto& token : tokens) {
            if (token.getType() == TokenType::Semi || token.getType() == TokenType::NewLine) {
                count = 0;
            } else if (token.getType() != TokenType::Eof && ++count > 256) {
                return {"", "Line " + std::to_string(token.getLine()) +
                            ": playground limit of 256 tokens per statement exceeded."};
            }
        }
#endif
        Parser parser(tokens);
        Environment environment;
        for (const auto& statement : parser.parse()) {
            statement->execute(environment, output);
        }
        return {output.str(), std::nullopt};
    } catch (const std::exception& error) {
        return {output.str(), std::string("Swim error: ") + error.what()};
    }
}
