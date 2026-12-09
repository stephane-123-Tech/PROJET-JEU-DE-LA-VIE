CXX=g++
CXXFLAGS=-Wall -std=c++17

SRC=main.cpp \
calculatrice.cpp \
pilevaleurs.cpp \
pileoperateurs.cpp \
token.cpp

all:
	$(CXX) $(SRC) \
	$(CXXFLAGS) \
	-o calculatrice

run:
	./calculatrice

clean:
	rm -f calculatrice