CC = gcc
PART1_DIR = ../../Part1Code
PART2_COMMON_FUNC_DIR = ../CommonFunctionality
CFLAGS = -Wall -I. -I$(PART1_DIR)

OBJS = client.o
PART1_OBJS = $(PART1_DIR)/terminalStateHandler.o $(PART1_DIR)/commandLineConstants.o
PART2_COMMON_FUNC_OBJS = $(PART2_COMMON_FUNC_DIR)/shellClientProxyService.o

client: $(OBJS) $(PART1_OBJS) $(PART2_COMMON_FUNC_OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(PART1_OBJS) $(PART2_COMMON_FUNC_OBJS) -o client

client.o: client.c $(PART2_COMMON_FUNC_DIR)/opcodes.h $(PART2_COMMON_FUNC_DIR)/shellClientProxyService.h $(PART1_DIR)/terminalStateHandler.h $(PART1_DIR)/commandLineConstants.h
	$(CC) $(CFLAGS) -c client.c

clean:
	rm -f *.o client