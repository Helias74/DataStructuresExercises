# === Variables de configuration ===
CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17
TARGET = main
SRC = main.cpp arbre_binaire.cpp
OBJ = $(SRC:.cpp=.o)

# === Règle principale ===
all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJ)

# === Compilation des .cpp en .o ===
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# === Nettoyage ===
clean:
	rm -f $(OBJ)

mrproper: clean
	rm -f $(TARGET)

# === Exécution ===
run: all
	./$(TARGET)