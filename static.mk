# Manuellt test för statiska objekt (Block, Building)
# Bygg:  make -f static.mk
# Kör:   ./test_static

CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -Weffc++ -Wold-style-cast -I.
LDFLAGS  = -lsfml-graphics -lsfml-window -lsfml-system

UNAME := $(shell uname)
ifeq ($(UNAME), Darwin)
    SFML_DIR := $(shell brew --prefix sfml@2)
    CXXFLAGS += -I$(SFML_DIR)/include
    LDFLAGS  := -L$(SFML_DIR)/lib $(LDFLAGS)
endif

SRC = src/objects/Game_Object.cc \
      src/objects/Static_objects/Block/block.cc \
      src/objects/Static_objects/Building/Shop/shop.cc \
      src/objects/Static_objects/Building/Casino/casino.cc

HDR = src/objects/Game_Object.h \
      src/objects/Static_objects/static_object.h \
      src/objects/Static_objects/Block/block.h \
      src/objects/Static_objects/Building/building.h \
      src/objects/Static_objects/Building/Shop/shop.h \
      src/objects/Static_objects/Building/Casino/casino.h

TEST = tests/manual/test_static_objects.cc

test_static: $(TEST) $(SRC) $(HDR)
	$(CXX) $(CXXFLAGS) $(TEST) $(SRC) -o test_static $(LDFLAGS)

clean:
	rm -f test_static

.PHONY: clean
