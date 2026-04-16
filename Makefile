CPP := g++
CFLAGS := -Wall
MFLAGS := -I/opt/X11/include -L/opt/X11/lib

all: clean main sphere

main: main.o souris.o
	$(CPP) $(CFLAGS) main.o souris.o -o main -lX11

main.o: main.cpp
	$(CPP) $(CFLAGS) -c main.cpp -o main.o $(MFLAGS) -lX11

souris.o: souris.cpp
	$(CPP) $(CFLAGS) -c souris.cpp -o souris.o

sphere: sphere.cpp
	$(CPP) $(CFLAGS) sphere.cpp -o sphere -lX11

clean:
	rm -f *.o main

.PHONY: all clean
