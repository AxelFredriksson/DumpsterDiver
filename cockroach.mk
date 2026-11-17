CXX 	 = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -Weffc++ -Wold-style-cast -I.
LDFLAGS  = -lsfml-graphics -lsfml-window -lsfml-system

SRC = src/objects/Game_Object.cc \
      src/objects/Moving_Objects/Moving_Object.cc \
      src/objects/Moving_Objects/Enemy/Enemy.cc\
      src/objects/Moving_Objects/Enemy/Cockroach/Cockroach.cc

HDR = src/objects/Game_Object.h \
      src/objects/Moving_Objects/Moving_Object.h \
      src/objects/Moving_Objects/Enemy/Enemy.h\
      src/objects/Moving_Objects/Enemy/Cockroach/Cockroach.h

TEST = tests/manual/test_cockroach.cc

test_cockroach: $(TEST) $(SRC) $(HDR)
	$(CXX) $(CXXFLAGS) $(TEST) $(SRC) -o test_cockroach $(LDFLAGS)

clean:
	rm -f test_cockroach

.PHONY: clean