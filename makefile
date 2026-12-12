exec: commun.o year_data.o age_data.o crash_data.o main.o
	gcc commun.o year_data.o age_data.o crash_data.o main.o -o exec


commun.o : commun.c commun.h
	gcc -c commun.c


YEAR_DATA.o : year_data.c year_data.h commun.h
	gcc -c year_data.c


AGE_DATA.o : age_data.c age_data.h commun.h
	gcc -c age_data.c


CRASH_DATA.o : crash_data.c crash_data.h commun.h
	gcc -c crash_data.c


main.o : main.c year_data.h age_data.h crash_data.h
	gcc -c main.c

