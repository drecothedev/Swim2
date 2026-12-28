INCLUDES = -I. -IError -IExpression -IHelpers -IHelpers/LexicalAnalysis -IParser -IStatements
HEADERS = $(wildcard *.h */*.h Helpers/LexicalAnalysis/*.h)
CORE = runner.cpp environment.cpp $(wildcard Error/*.cpp Expression/*.cpp Helpers/*.cpp Helpers/LexicalAnalysis/*.cpp Parser/*.cpp Statements/*.cpp)
OBJECTS = main.o $(CORE:.cpp=.o)

Swim: $(OBJECTS)
	$(CXX) -std=c++20 -o $@ $^

%.o: %.cpp $(HEADERS)
	$(CXX) -std=c++20 $(INCLUDES) -c $< -o $@

.PHONY: clean
clean:
	rm -f $(OBJECTS) Swim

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
