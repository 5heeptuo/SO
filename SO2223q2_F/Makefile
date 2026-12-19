P = watchPID watchPID2
all: $(P)

watchPID: watchPID.c
	gcc -Wall -o watchPID watchPID.c
watchPID2: watchPID2.c
	gcc -Wall -o watchPID2 watchPID2.c

clean: 
	rm -f $(P)

