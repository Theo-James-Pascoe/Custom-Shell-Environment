CC = gcc
PART1_DIR = ../../Part1Code
CFLAGS = -Wall -I. -I$(PART1_DIR)

OBJ = shellClientProxyService.o

# Rule to build the object file
shellClientProxyService.o: shellClientProxyService.c shellClientProxyService.h $(PART1_DIR)/commandLineConstants.h
	gcc -Wall -I. -I$(PART1_DIR) -c shellClientProxyService.c

clean:
	rm -f *.o