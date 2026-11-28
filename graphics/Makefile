# Compila la demo de la parte grafica (requiere SFML 3).
#   make           -> compila ./test_graphics
#   make run       -> compila y ejecuta la demo
#   make clean     -> borra lo compilado
#
# Si SFML esta instalado en otra carpeta: make SFML=/ruta/a/sfml

CXX      ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -O2
SFML     ?=

ifneq ($(SFML),)
  CXXFLAGS += -I$(SFML)/include
  LDFLAGS  += -L$(SFML)/lib -Wl,-rpath,$(SFML)/lib
endif

LIBS     = -lsfml-graphics -lsfml-window -lsfml-system
FUENTES  = $(filter-out test_graphics.cpp,$(wildcard *.cpp))
OBJETOS  = $(FUENTES:.cpp=.o)

test_graphics: test_graphics.o $(OBJETOS)
	$(CXX) $^ -o $@ $(LDFLAGS) $(LIBS)

%.o: %.cpp $(wildcard *.h)
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: test_graphics
	./test_graphics

clean:
	rm -f *.o test_graphics

.PHONY: run clean
