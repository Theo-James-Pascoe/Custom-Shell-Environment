CC = gcc
BUILTINS_DIR = Builtins
CFLAGS = -Wall -I. -I$(BUILTINS_DIR)

OBJS = main.o token.o command.o commandLineProcessor.o streamRedirection.o terminalStateHandler.o inputHandler.o inputKeyBehaviors.o bangOperatorSubstitution.o wildcard.o prompt.o pwd.o cd.o history.o exit.o pipes.o signalHandling.o commandLineConstants.o

main: $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o main

main.o: main.c command.h token.h commandLineProcessor.h inputHandler.h bangOperatorSubstitution.h wildcard.h $(BUILTINS_DIR)/prompt.h signalHandling.h
	$(CC) $(CFLAGS) -c main.c

commandLineProcessor.o: commandLineProcessor.c command.h streamRedirection.h signalHandling.h separatorConstants.h
	$(CC) $(CFLAGS) -c commandLineProcessor.c

command.o: command.c command.h separatorConstants.h
	$(CC) $(CFLAGS) -c command.c

token.o: token.c token.h commandLineConstants.h
	$(CC) $(CFLAGS) -c token.c

streamRedirection.o: streamRedirection.c streamRedirection.h
	$(CC) $(CFLAGS) -c streamRedirection.c

terminalStateHandler.o: terminalStateHandler.c terminalStateHandler.h
	$(CC) $(CFLAGS) -c terminalStateHandler.c

inputHandler.o: inputHandler.c inputHandler.h
	$(CC) $(CFLAGS) -c inputHandler.c

inputKeyBehaviors.o: inputKeyBehaviors.c inputKeyBehaviors.h
	$(CC) $(CFLAGS) -c inputKeyBehaviors.c

bangOperatorSubstitution.o: bangOperatorSubstitution.c bangOperatorSubstitution.h commandLineConstants.h
	$(CC) $(CFLAGS) -c bangOperatorSubstitution.c

wildcard.o: wildcard.c wildcard.h commandLineConstants.h
	$(CC) $(CFLAGS) -c wildcard.c

prompt.o: $(BUILTINS_DIR)/prompt.c $(BUILTINS_DIR)/prompt.h command.h
	$(CC) $(CFLAGS) -c $(BUILTINS_DIR)/prompt.c

pwd.o: $(BUILTINS_DIR)/pwd.c $(BUILTINS_DIR)/pwd.h command.h
	$(CC) $(CFLAGS) -c $(BUILTINS_DIR)/pwd.c

cd.o: $(BUILTINS_DIR)/cd.c $(BUILTINS_DIR)/cd.h command.h
	$(CC) $(CFLAGS) -c $(BUILTINS_DIR)/cd.c

history.o: $(BUILTINS_DIR)/history.c $(BUILTINS_DIR)/history.h command.h
	$(CC) $(CFLAGS) -c $(BUILTINS_DIR)/history.c

exit.o: $(BUILTINS_DIR)/exit.c $(BUILTINS_DIR)/exit.h command.h
	$(CC) $(CFLAGS) -c $(BUILTINS_DIR)/exit.c

pipes.o: pipes.c pipes.h
	$(CC) $(CFLAGS) -c pipes.c

signalHandling.o: signalHandling.c signalHandling.h
	$(CC) $(CFLAGS) -c signalHandling.c

commandLineConstants.o: commandLineConstants.c commandLineConstants.h
	$(CC) $(CFLAGS) -c commandLineConstants.c

clean:
	rm -f *.o main