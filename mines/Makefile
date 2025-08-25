CC = gcc
CFLAGS = -Wall -std=c99 -Werror -pedantic -g 
LIBS = -lSDL2 -lSDL2_image -lSDL2_ttf -lm 
OBJ = main.o gameboard.o random.o linkedList.o window.o
EXEC = mines

ifdef DEBUG
CFLAGS += -D DEBUG=1
DEBUG : clean $(EXEC)
endif

$(EXEC) : $(OBJ)
	$(CC) $(OBJ) -o $(EXEC) $(LIBS)

main.o : main.c macros.h constants.h random.h gameboard.h linkedList.h window.h
	$(CC) -c main.c $(CFLAGS)

window.o : window.c window.h macros.h constants.h random.h gameboard.h linkedList.h
	$(CC) -c window.c $(CFLAGS)

gameboard.o : gameboard.c gameboard.h macros.h random.h
	$(CC) -c gameboard.c $(CFLAGS)

linkedList.o : linkedList.c linkedList.h
	$(CC) -c linkedList.c $(CFLAGS)

clean:
	rm -f $(EXEC) $(OBJ)
