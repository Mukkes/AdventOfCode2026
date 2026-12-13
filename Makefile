CC = gcc
CFLAGS = -Wall
objects = AdventOfCode.o 

all: AdventOfCode

AdventOfCode: $(objects)
	$(CC) $(CFLAGS) $^ -o AdventOfCode

$(objects): %.o: %.c
	$(CC) $(CFLAGS) -c $^ -o $@

clean:
	rm -f *.o AdventOfCode
