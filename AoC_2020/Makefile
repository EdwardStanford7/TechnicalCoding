CXXFLAGS ?= -O2
SOURCES := main.cpp $(wildcard day*.cpp)
OBJECTS := $(SOURCES:%.cpp=.build/%.o)

.PHONY: run build clean
run: build
	./.build/aoc2020 $(if $(DAY),"$(DAY)")

build: .build/aoc2020

.build/aoc2020: $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(LDFLAGS) $^ $(LDLIBS) -o $@

.build/%.o: %.cpp days.hpp | .build
	$(CXX) $(CPPFLAGS) -std=c++2a $(CXXFLAGS) -c $< -o $@

.build:
	mkdir -p $@

clean:
	$(RM) -r .build
