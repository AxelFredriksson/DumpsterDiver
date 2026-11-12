CXX 	 = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -Weffc++ -Wold-style-cast -I.
LDFLAGS  = -lsfml-graphics -lsfml-window -lsfml-system

SRC = Game_Objects/Game_Object.cc \
      Game_Objects/Moving_Objects/Moving_Object.cc \
      Game_Objects/Moving_Objects/Player/Player.cc

HDR = Game_Objects/Game_Object.h \
      Game_Objects/Moving_Objects/Moving_Object.h \
      Game_Objects/Moving_Objects/Player/Player.h

TEST = Game_Objects/Moving_Objects/Player/test_player.cc

test_player: $(TEST) $(SRC) $(HDR)
	$(CXX) $(CXXFLAGS) $(TEST) $(SRC) -o test_player $(LDFLAGS)

clean:
	rm -f test_player

.PHONY: clean