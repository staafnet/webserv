NAME		= webserv
CXX			= c++
CXXFLAGS	= -Wall -Wextra -Werror -std=c++98
SRCS		= $(wildcard src/*.cpp)
OBJS		= $(SRCS:src/%.cpp=obj/%.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)
	@echo "Webserv compiled successfully!"

obj/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -I include -c $< -o $@

clean:
	@rm -rf obj
	@echo "Object files cleaned"

fclean: clean
	@rm -f $(NAME)
	@echo "Executable removed"
	
re: fclean all

.PHONY: all clean fclean re
