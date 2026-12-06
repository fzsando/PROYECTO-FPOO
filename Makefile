CXX      ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -O2 -I. -Imodelo -Ivista -Icontrolador -Igraphics
SFML     ?=

ifneq ($(SFML),)
  CXXFLAGS += -I$(SFML)/include
  LDFLAGS  += -L$(SFML)/lib -Wl,-rpath,$(SFML)/lib
endif

LIBS            = -lsfml-graphics -lsfml-window -lsfml-system
SRC_MODELO      = $(wildcard modelo/*.cpp)
SRC_VISTA       = $(wildcard vista/*.cpp)
SRC_CONTROLADOR = $(wildcard controlador/*.cpp)
SRC_GRAPHICS    = $(filter-out graphics/test_graphics.cpp, $(wildcard graphics/*.cpp))

SRCS   = main.cpp $(SRC_MODELO) $(SRC_VISTA) $(SRC_CONTROLADOR) $(SRC_GRAPHICS)
TARGET = juego.exe

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET) $(LDFLAGS) $(LIBS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean
