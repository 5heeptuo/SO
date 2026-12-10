all: Npidstat scheduler scheduler_plus

Npidsstat: Npidstat.c
	gcc -o Npidstat Npidstat.c

scheduler: scheduler.c
	gcc -o scheduler scheduler.c

scheduler_plus: scheduler_plus.c
	gcc -o scheduler_plus scheduler_plus.c

clean:
	rm -f Npidstat scheduler scheduler_plus