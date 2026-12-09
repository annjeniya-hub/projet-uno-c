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
