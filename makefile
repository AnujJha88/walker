walker:
	gcc -Wall -Wextra -Wpedantic -g -o walker random_walk.c `sdl2-config --cflags --libs`

clean:
	rm -f walker
