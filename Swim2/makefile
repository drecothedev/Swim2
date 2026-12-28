directories := Environment Error Expression Helpers LexicalAnalysis Parser Statement Visitor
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
