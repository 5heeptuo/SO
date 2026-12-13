all: concat gen_moves rps

concat: concat.c
	gcc -Wall -o concat concat.c
gen_moves: gen_moves.c
	gcc -Wall -o gen_moves gen_moves.c
rps: rps.c
	gcc -Wall -o rps rps.c

clean:
	rm -f concat gen_moves rps

