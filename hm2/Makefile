CC = gcc
CFLAGS = -Wall -fPIC -O2
LDLIBS = -ldl

all: libreal.so main link_app preload.so

libreal.so: real_funcs.c
	$(CC) $(CFLAGS) -shared -o libreal.so real_funcs.c

main: main.o
	$(CC) -o main main.o -L. -lreal

link_app: main.o interpose_link.o
	$(CC) -o link_app main.o interpose_link.o -L. -lreal

preload.so: interpose_load.c
	$(CC) $(CFLAGS) -shared -o preload.so interpose_load.c $(LDLIBS)

main.o: main.c
	$(CC) $(CFLAGS) -c main.c -o main.o

interpose_link.o: interpose_link.c
	$(CC) $(CFLAGS) -c interpose_link.c -o interpose_link.o

clean:
	rm -f *.o main link_app libreal.so preload.so
