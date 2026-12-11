all: exec

exec: main.o
	gcc main.o -o exec

main.o: main.c
	gcc -c main.c -o main.o

clean:
	rm -f main.o exec
