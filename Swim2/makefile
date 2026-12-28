INCLUDES = -IError -IExpression -IHelpers -IHelpers/LexicalAnalysis -IParser -IStatements
HEADERS = $(wildcard *.h */*.h Helpers/LexicalAnalysis/*.h)
Swim: main.o error.o lexicalAnalysisError.o binaryExpression.o runner.o groupingExpression.o numberExpression.o unaryExpression.o helpers.o lexer.o token.o parser.o printStatement.o varDeclaration.o
	g++ -std=c++20 -o Swim main.o error.o lexicalAnalysisError.o binaryExpression.o runner.o groupingExpression.o numberExpression.o unaryExpression.o helpers.o lexer.o token.o parser.o printStatement.o varDeclaration.o
main.o: main.cpp runner.h
	g++ -std=c++20 -IError -IExpression -IHelpers -IHelpers/LexicalAnalysis -IParser -IStatements -c main.cpp
error.o: Error/error.cpp Error/error.h
	g++ -std=c++20 -IError -c Error/error.cpp
lexicalAnalysisError.o: Error/lexicalAnalysisError.cpp Error/lexicalAnalysisError.h Error/error.h
	g++ -std=c++20 -IError -c Error/lexicalAnalysisError.cpp
binaryExpression.o: Expression/binaryExpression.cpp Expression/binaryExpression.h
	g++ -std=c++20 -IExpression -IHelpers/LexicalAnalysis -c Expression/binaryExpression.cpp
runner.o: runner.cpp runner.h $(HEADERS)
	g++ -std=c++20 $(INCLUDES) -c runner.cpp
groupingExpression.o: Expression/groupingExpression.cpp Expression/groupingExpression.h
	g++ -std=c++20 -IExpression -c Expression/groupingExpression.cpp
numberExpression.o: Expression/numberExpression.cpp Expression/numberExpression.h
	g++ -std=c++20 -IExpression -c Expression/numberExpression.cpp
unaryExpression.o: Expression/unaryExpression.cpp Expression/unaryExpression.h
	g++ -std=c++20 -IExpression -c Expression/unaryExpression.cpp
helpers.o: Helpers/helpers.cpp Helpers/helpers.h
	g++ -std=c++20 -IHelpers -c Helpers/helpers.cpp
lexer.o: Helpers/LexicalAnalysis/lexer.cpp Helpers/LexicalAnalysis/lexer.h
	g++ -std=c++20 -IError -IHelpers/LexicalAnalysis -c Helpers/LexicalAnalysis/lexer.cpp
token.o: Helpers/LexicalAnalysis/token.cpp Helpers/LexicalAnalysis/token.h
	g++ -std=c++20 -IHelpers/LexicalAnalysis -c Helpers/LexicalAnalysis/token.cpp
parser.o: Parser/parser.cpp Parser/parser.h
	g++ -std=c++20 -IError -IExpression -IHelpers/LexicalAnalysis -IParser -IStatements -c Parser/parser.cpp
printStatement.o: Statements/printStatement.cpp Statements/printStatement.h
	g++ -std=c++20 -IExpression -IStatements -c Statements/printStatement.cpp
varDeclaration.o: Statements/varDeclaration.cpp Statements/varDeclaration.h
	g++ -std=c++20 -IExpression -IHelpers/LexicalAnalysis -IStatements -c Statements/varDeclaration.cpp
clean:
	rm -f *.o Swim

CORE = runner.cpp $(wildcard Error/*.cpp Expression/*.cpp Helpers/*.cpp Helpers/LexicalAnalysis/*.cpp Parser/*.cpp Statements/*.cpp)

.PHONY: wasm test test-wasm
wasm: $(CORE) wasm.cpp $(HEADERS)
	mkdir -p build
	em++ -std=c++20 -O2 $(INCLUDES) $(CORE) wasm.cpp --bind --no-entry \
		-fexceptions -sMODULARIZE=1 -sEXPORT_ES6=1 -sSTACK_SIZE=4194304 \
		-sALLOW_MEMORY_GROWTH=1 -o build/swim.mjs

test: Swim
	mkdir -p build
	node test.mjs

test-wasm: Swim wasm
	node test.mjs --wasm
