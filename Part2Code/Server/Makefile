CC = gcc
PART1_DIR = ../../Part1Code
PART2_COMMON_FUNC_DIR = ../CommonFunctionality
CFLAGS = -Wall -I. -I$(PART1_DIR)

OBJS = server.o clientLoginHandler.o terminalHosting.o shellTypeConstants.o
PART1_OBJS = $(PART1_DIR)/commandLineConstants.o
PART2_COMMON_FUNC_OBJS = $(PART2_COMMON_FUNC_DIR)/shellClientProxyService.o

server: $(OBJS) $(PART1_OBJS) $(PART2_COMMON_FUNC_OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(PART1_OBJS) $(PART2_COMMON_FUNC_OBJS) -o server

server.o: server.c clientLoginHandler.h terminalHosting.h shellTypeConstants.h $(PART2_COMMON_FUNC_DIR)/opcodes.h
	$(CC) $(CFLAGS) -c server.c

clientLoginHandler.o: clientLoginHandler.c clientLoginHandler.h $(PART1_DIR)/commandLineConstants.h $(PART2_COMMON_FUNC_DIR)/opcodes.h
	$(CC) $(CFLAGS) -c clientLoginHandler.c

terminalHosting.o: terminalHosting.c terminalHosting.h shellTypeConstants.h $(PART2_COMMON_FUNC_DIR)/shellClientProxyService.h
	$(CC) $(CFLAGS) -c terminalHosting.c

shellTypeConstants.o: shellTypeConstants.c shellTypeConstants.h
	$(CC) $(CFLAGS) -c shellTypeConstants.c

clean:
	rm -f *.o server