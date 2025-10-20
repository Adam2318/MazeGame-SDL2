CC = gcc
CFLAGS = -Wall -Wextra -std=c99

SDL_FLAGS = `sdl2-config --cflags --libs` -lSDL2_image -lSDL2_mixer -lSDL2_ttf -lm

SRC_DIRS = src/affichage src/algos src/logic src/utils

SRC = $(foreach dir,$(SRC_DIRS),$(wildcard $(dir)/*.c)) src/jeu.c

OBJ = $(SRC:.c=.o)

HEADERS = $(wildcard src/**/*.h)

TARGET = jeu

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ) $(SDL_FLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
