CXX 	 = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -Weffc++ -Wold-style-cast -I.
LDFLAGS  = -lsfml-graphics -lsfml-window -lsfml-system

UNAME := $(shell uname)
ifeq ($(UNAME), Darwin)
    SFML_DIR := $(shell brew --prefix sfml@2)
    CXXFLAGS += -I$(SFML_DIR)/include
    LDFLAGS  := -L$(SFML_DIR)/lib $(LDFLAGS)
endif

SRC = src/objects/Game_Object.cc \
      src/objects/Moving_Objects/Moving_Object.cc \
      src/objects/Moving_Objects/Player/Player.cc \
      src/objects/Moving_Objects/Player/Backpack.cc \
      src/objects/Moving_Objects/Player/Toolbar.cc

HDR = src/objects/Game_Object.h \
      src/objects/Moving_Objects/Moving_Object.h \
      src/objects/Moving_Objects/Player/Player.h \
      src/objects/Moving_Objects/Player/Backpack.h \
      src/objects/Moving_Objects/Player/Toolbar.h

TEST = tests/manual/test_player.cc

test_player: $(TEST) $(SRC) $(HDR)
	$(CXX) $(CXXFLAGS) $(TEST) $(SRC) -o test_player $(LDFLAGS)

clean:
	rm -f test_player

.PHONY: clean