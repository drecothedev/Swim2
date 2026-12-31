directories := Environment Error Expression Helpers LexicalAnalysis Parser Statement SymbolTable Visitor
sources := main.cpp $(wildcard $(addsuffix /*.cpp,$(directories)))
objects := $(sources:.cpp=.o)

CPPFLAGS += $(addprefix -I,$(directories))
CXXFLAGS += -std=c++20 -MMD -MP

Swim: $(objects) | check-identifier
	$(CXX) $(LDFLAGS) -o $@ $^ $(LDLIBS)

.PHONY: check-identifier
check-identifier: Expression/identifierExpression.h
	$(CXX) $(CPPFLAGS) $(filter-out -MMD -MP,$(CXXFLAGS)) -x c++ -fsyntax-only $<

.PHONY: clean
clean:
	rm -f $(objects) $(objects:.o=.d) Swim

-include $(objects:.o=.d)

PYTHON ?= python3
.PHONY: test test-integration test-negative test-regression test-clean
test:
	$(PYTHON) ../Tests/run_tests.py

test-integration test-negative test-regression:
	$(PYTHON) ../Tests/run_tests.py $(@:test-%=%)

test-clean:
	rm -f ../Tests/Results/latest.txt ../Tests/Results/latest.json ../Tests/Results/compatibility.json
