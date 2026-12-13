CC ?= gcc
CFLAGS = -std=c11 -Wall -Wextra -Iinclude
TARGET = uno_proto.exe

SRCS = src/main.c src/config.c src/carte.c src/paquet.c src/joueur.c src/partie.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	del /Q src\*.o 2>nul || exit 0

fclean: clean
	del /Q $(TARGET) 2>nul || exit 0

re: fclean all

.PHONY: all clean fclean re

# ----- Interface graphique (Raylib) -----
RAYLIB   = C:/raylib
GUI_SRCS = src/main_ig.c src/config.c src/carte.c src/paquet.c src/joueur.c src/partie.c
GUI_LIBS = -L$(RAYLIB)/lib -lraylib -lopengl32 -lgdi32 -lwinmm

gui:
	gcc $(CFLAGS) -I$(RAYLIB)/include -o uno_gui.exe $(GUI_SRCS) $(GUI_LIBS)

.PHONY: gui
