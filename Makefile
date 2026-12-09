CFLAGS=-Wall -Wextra -std=c11 -pedantic `pkg-config --cflags sdl2`
LIBS=`pkg-config --libs sdl2` -lm

all:
	$(CC) $(CFLAGS) -o Asteroids main.c game.c vector.c ship.c asteroid.c bullet.c $(LIBS)
