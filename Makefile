##
## EPITECH PROJECT, 2026
## Makefile
## File description:
## Make the file
##

CC		=	epiclang

CFLAGS	=	-Wall -Wextra -pedantic

CSFML = -l csfml-graphics -l csfml-window -l csfml-audio -l csfml-system -lm

SRC_DIR	=	src/

LIB_DIR	=	lib/

SRC		=	$(LIB_DIR)mstrcat.c	\
			$(LIB_DIR)strtowarr.c	\
			$(SRC_DIR)main.c \
			$(SRC_DIR)boot/boot_menu.c \
			$(SRC_DIR)UI/buttons.c \
			$(SRC_DIR)UI/panel.c \
			$(SRC_DIR)UI/init_buttons.c	\
			$(SRC_DIR)event_gestion.c \
			$(SRC_DIR)save.c \
			$(SRC_DIR)isometrics/compute.c

NAME	=	my_world

OBJ		=	$(SRC:.c=.o)

all:	$(NAME)

$(NAME):	$(OBJ)
	$(CC) -o $(NAME) $(OBJ) $(CFLAGS) $(CSFML)

clean:
	rm -f $(OBJ)

fclean:	clean
	rm -f $(NAME)

re:	fclean all

.PHONY:	all clean fclean re 
