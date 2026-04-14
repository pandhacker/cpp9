NAME		=	RPN

CC			=	c++
FLAG		=	-Wall -Wextra -Werror -std=c++98 

LISTCPP		=	main.cpp \
				
SRC_DIR		=	./core/
SRC			=	$(addprefix $(SRC_DIR),$(LISTCPP))
OBJ			=	$(SRC:.cpp=.o)
DEP         =	$(OBJ:.o=.d)

%.o : %.cpp
	$(CC) $(FLAG) -MMD -MP -c $< -o $@

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(OBJ) -o $(NAME) 
clean:
	rm -f $(OBJ) $(DEP)
	
fclean: clean
	rm -f $(NAME)
 
re: fclean all

.PHONY: all bonus clean fclean re

-include $(DEP)