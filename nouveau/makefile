CXX = g++

CXXFLAGS = -std=c++17 -Wall -Wextra -I.

LDFLAGS = -lsfml-graphics -lsfml-window -lsfml-system

TARGET = jeuDeLaVie

SRC = \
main.cpp \
cellule.cpp \
cellulejeu.cpp \
voisinage.cpp \
regleconway.cpp \
grille.cpp \
simulation.cpp \
actiondemarrer.cpp \
actionpause.cpp \
actionreset.cpp \
actiongenerationsuivante.cpp \
actionaleatoire.cpp \
celluleobstacle.cpp \

OBJ = $(SRC:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(OBJ) -o $(TARGET) $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(TARGET)

re: fclean all

run: all
	./$(TARGET)

.PHONY: all clean fclean re run