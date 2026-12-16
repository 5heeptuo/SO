PROGRAMS = matrixgen matrixver matrixcomp
all: $(PROGRAMS)

matrixgen: matrixgen.c
	gcc -Wall -o matrixgen matrixgen.c

matrixver: matrixver.c
	gcc -Wall -o matrixver matrixver.c

matrixcomp: matrixcomp.c
	gcc -Wall -o matrixcomp matrixcomp.c

clean:
	rm -f $(PROGRAMS)

