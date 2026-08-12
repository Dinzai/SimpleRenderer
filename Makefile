build:
	g++ main.cpp `pkg-config --cflags sdl3` `pkg-config --libs sdl3` -lm -o main