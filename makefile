exec: commun.o YEAR_DATA.o AGE_DATA.o CRASH_DATA.o main.o
	gcc commun.o YEAR_DATA.o AGE_DATA.o CRASH_DATA.o main.o -o exec


commun.o : commun.c commun.h
	gcc -c commun.c


YEAR_DATA.o : YEAR_DATA.c YEAR_DATA.h commun.h
	gcc -c YEAR_DATA.c


AGE_DATA.o : AGE_DATA.c AGE_DATA.h commun.h
	gcc -c AGE_DATA.c


CRASH_DATA.o : CRASH_DATA.c CRASH_DATA.h commun.h
	gcc -c CRASH_DATA.c


main.o : main.c YEAR_DATA.h AGE_DATA.h CRASH_DATA.h
	gcc -c main.c

