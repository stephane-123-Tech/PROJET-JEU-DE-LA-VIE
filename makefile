CXX=g++
CXXFLAGS=-Wall -std=c++17

SFML=-lsfml-graphics \
     -lsfml-window \
     -lsfml-system

SRC=main.cpp \
    cellules.cpp \
    cellulejeu.cpp \
	grille.cpp \
    test.cpp

all:
	$(CXX) $(SRC) \
	$(CXXFLAGS) \
	-o jeuDeLaVie \
	$(SFML)

run:
	./jeuDeLaVie

clean:
	rm -f jeuDeLaVie