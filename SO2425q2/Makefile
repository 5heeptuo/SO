all: pstracker creator launcher

pstracker: pstracker.c
	gcc -Wall -o pstracker pstracker.c

creator: creator.c
	gcc -o creator creator.c

launcher: launcher.c
	gcc -Wall -o launcher launcher.c
clean:
	rm -f pstracker creator launcher