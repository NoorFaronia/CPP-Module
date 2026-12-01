# Program name
NAME = BraiiiiiiinnnzzzZ

# Compiler
CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98

# Sources
SRC =	 main.cpp\
		 Zombie.cpp\
		 newZombie.cpp\
		 randomChump.cpp

# Header
HED = Zombie.hpp

# Objects
OBJ = $(SRC:.cpp=.o)

# Default rule
all: $(NAME)

# Build program
$(NAME): $(OBJ)
	$(CXX) $(CXXFLAGS) $(OBJ) -o $(NAME)

# Compile .cpp to .o
%.o: %.cpp $(HED)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean object files
clean:
	rm -f $(OBJ)

# Full clean
fclean: clean
	rm -f $(NAME)

# Recompile
re: fclean all

.PHONY: all clean fclean re