CXX = g++

CXXFLAGS = -std=c++17 -Wall -Wextra -I. -MMD -MP

LDFLAGS = -lsfml-graphics -lsfml-window -lsfml-system

TARGET = jeuDeLaVie
TEST_TARGET = tests

# Partie logique : aucune dependance a SFML
SRC_LOGIQUE = \
	cellule.cpp \
	cellulejeu.cpp \
	celluleobstacle.cpp \
	voisinage.cpp \
	etatvivant.cpp \
	etatmort.cpp \
	regleconway.cpp \
	grille.cpp \
	simulation.cpp \
	actiondemarrer.cpp \
	actionpause.cpp \
	actionreset.cpp \
	actiongenerationsuivante.cpp \
	actionaleatoire.cpp \
	chargeurgrille.cpp \
	exporteurgrille.cpp \
	modeconsole.cpp \
	modeconsoleinteractif.cpp \
	vueconsole.cpp

# Partie graphique (SFML)
SRC_SFML = \
	vuesfml.cpp \
	modegraphique.cpp \
	main.cpp

SRC_TEST = \
	testeurgrille.cpp \
	tests.cpp

OBJ_LOGIQUE = $(SRC_LOGIQUE:.cpp=.o)
OBJ_SFML = $(SRC_SFML:.cpp=.o)
OBJ_TEST = $(SRC_TEST:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJ_LOGIQUE) $(OBJ_SFML)
	$(CXX) $^ -o $@ $(LDFLAGS)

$(TEST_TARGET): $(OBJ_LOGIQUE) $(OBJ_TEST)
	$(CXX) $^ -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

-include $(OBJ_LOGIQUE:.o=.d) $(OBJ_SFML:.o=.d) $(OBJ_TEST:.o=.d)

test: $(TEST_TARGET)
	./$(TEST_TARGET)

clean:
	rm -f $(OBJ_LOGIQUE) $(OBJ_SFML) $(OBJ_TEST) *.d

fclean: clean
	rm -f $(TARGET) $(TEST_TARGET)

re: fclean all

.PHONY: all test clean fclean re
