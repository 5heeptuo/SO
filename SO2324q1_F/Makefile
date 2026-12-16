PRO = parser modifier multiparser
all: $(PRO)

parser: parser.c
	gcc -Wall -o parser parser.c
modifier: modifier.c
	gcc -Wall -o modifier modifier.c
multiparser: multiparser.c
	gcc -Wall -o multiparser multiparser.c

clean:
	rm -f $(PRO)
