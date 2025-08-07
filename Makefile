# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: dlippelt <dlippelt@student.codam.nl>       +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/08/07 16:37:38 by dlippelt          #+#    #+#              #
#    Updated: 2025/08/07 16:44:47 by dlippelt         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME =		cxxman

CXX =		c++
MKDIR =		mkdir -p
RM =		rm -rf
VALG =		valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes

CXXSTD =	-std=c++17
CXXFLAGS =	-Wall -Werror -Wextra -g3
IFLAGS =	-I$(INCDIR)
LINK =		-c
OUTPUT =	-o

SRCDIR =	./src
INCDIR =	./inc
OBJDIR =	./obj

SRCS =		main.cpp \
			gameLoop.cpp \
			setup.cpp \
			Session.cpp

HDRS =		gameLoop.hpp \
			setup.hpp \
			Session.hpp

OBJS =		$(addprefix $(OBJDIR)/, $(SRCS:.cpp=.o))

all: $(NAME)

$(OBJDIR):
	$(MKDIR) $@

$(NAME): $(OBJDIR) $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) $(OUTPUT) $@

$(OBJDIR)/%.o: $(SRCDIR)/%.cpp $(addprefix $(INCDIR)/, $(HDRS))
	$(CXX) $(CXXSTD) $(CXXFLAGS) $(IFLAGS) $(LINK) $< $(OUTPUT) $@

clean:
	$(RM) $(OBJDIR)
	$(RM) *.xml

fclean: clean
	$(RM) $(NAME)

re: fclean all

valg: $(NAME)
	$(VALG) ./$(NAME)

memory: CXXFLAGS += -fsanitize=address
memory: re

.PHONY: all clean fclean re valg memory
