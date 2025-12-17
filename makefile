prog: main.c
	gcc -o prog main.c `sdl2-config --cflags --libs` -lm

clean:
	rm -f *.o