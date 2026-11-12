CXX	= g++
CCFLAGS = -std=c++17 -Wall -Wextra -Weffc++ -Woverloaded-virtual -Wold-style-cast
LDFLAGS = -lsfml-window -lsfml-graphics -lsfml-system

SRC = $(shell find src -name '*.cc') # alla .cc filer i src/
OBJ = $(SRC:.cc=.o) # alla .o filer i /src
LIB = $(filter-out src/main.o, $(OBJ)) # alla filer utom main.o (används för att kompilera tester)

TEST_SRC = $(shell find tests -name '*.cc')
TEST_OBJ = $(TEST_SRC:.cc=.o)

all: game test

game: $(OBJ)
	$(CXX) $^ -o $@ $(LDFLAGS)

%.o: %.cc
	$(CXX) $(CCFLAGS) -c $< -o $@

test: $(LIB) $(TEST_OBJ)	
	$(CXX) $^ -o $@ $(LDFLAGS)

test_%: tests/test_%.o tests/test_main.o $(LIB)
	$(CXX) $^ -o $@ $(LDFLAGS)

clean:
	rm -rf $(OBJ) $(TEST_OBJ) game test test_*