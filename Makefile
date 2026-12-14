CXX	= g++
CCFLAGS = -std=c++17 -Wall -Wextra -pedantic -Weffc++ -Woverloaded-virtual -Wold-style-cast -MMD -MP -I.
LDFLAGS = -lsfml-window -lsfml-graphics -lsfml-audio -lsfml-system

UNAME := $(shell uname)
ifeq ($(UNAME), Darwin)
    SFML_DIR := $(shell brew --prefix sfml@2)
    CCFLAGS  += -I$(SFML_DIR)/include
    LDFLAGS  := -L$(SFML_DIR)/lib $(LDFLAGS)
endif

SRC = $(shell find src -name '*.cc') # alla .cc-filer i src/
OBJ = $(SRC:.cc=.o) # alla .o-filer i src/
LIB = $(filter-out src/main.o, $(OBJ)) # alla .o-filer utom main.o (används för att kompilera tester)

TEST_SRC = $(wildcard tests/*.cc)
TEST_OBJ = $(TEST_SRC:.cc=.o)

DEP = $(OBJ:.o=.d) $(TEST_OBJ:.o=.d)

all: game test

game: $(OBJ)
	$(CXX) $^ -o $@ $(LDFLAGS)

%.o: %.cc
	$(CXX) $(CCFLAGS) -c $< -o $@

test: $(LIB) $(TEST_OBJ)	
	$(CXX) $^ -o $@ $(LDFLAGS)

test_%: tests/test_%.o tests/test_main.o $(LIB)
	$(CXX) $^ -o $@ $(LDFLAGS)

manual_%: tests/manual/test_%.o $(LIB)
	$(CXX) $^ -o $@ $(LDFLAGS)

clean:
	rm -rf $(OBJ) $(TEST_OBJ) $(DEP) game test test_* manual_* tests/manual/*.o tests/manual/*.d

mclean:
	rm -rf game test test_* manual_*

-include $(DEP)