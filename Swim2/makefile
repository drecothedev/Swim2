miniLoupe: main.o error.o lexicalAnalysisError.o binaryExpr.o expression.o groupingExpr.o numberExpr.o unaryExpr.o helpers.o lexer.o token.o parser.o printStatement.o varDeclaration.o
	g++ -std=c++20 -o miniLoupe main.o error.o lexicalAnalysisError.o binaryExpr.o expression.o groupingExpr.o numberExpr.o unaryExpr.o helpers.o lexer.o token.o parser.o printStatement.o varDeclaration.o
main.o: main.cpp
	g++ -std=c++20 -IError -IExpression -IHelpers -IHelpers/LexicalAnalysis -IParser -IStatements -c main.cpp
error.o: Error/error.cpp Error/error.h
	g++ -std=c++20 -IError -c Error/error.cpp
lexicalAnalysisError.o: Error/lexicalAnalysisError.cpp Error/lexicalAnalysisError.h Error/error.h
	g++ -std=c++20 -IError -c Error/lexicalAnalysisError.cpp
binaryExpr.o: Expression/binaryExpr.cpp Expression/binaryExpr.h
	g++ -std=c++20 -IExpression -IHelpers/LexicalAnalysis -c Expression/binaryExpr.cpp
expression.o: Expression/expression.cpp Expression/expression.h
	g++ -std=c++20 -IExpression -c Expression/expression.cpp
groupingExpr.o: Expression/groupingExpr.cpp Expression/groupingExpr.h
	g++ -std=c++20 -IExpression -c Expression/groupingExpr.cpp
numberExpr.o: Expression/numberExpr.cpp Expression/numberExpr.h
	g++ -std=c++20 -IExpression -c Expression/numberExpr.cpp
unaryExpr.o: Expression/unaryExpr.cpp Expression/unaryExpr.h
	g++ -std=c++20 -IExpression -c Expression/unaryExpr.cpp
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
	rm -f *.o miniLoupe
