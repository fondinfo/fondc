CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -pedantic

board_game: main.o board_game.o
	$(CC) main.o board_game.o -o board_game

main.o: main.c board_game.h
	$(CC) $(CFLAGS) -c main.c

board_game.o: board_game.c board_game.h
	$(CC) $(CFLAGS) -c board_game.c

test_board_game: test_board_game.o board_game.o
	$(CC) test_board_game.o board_game.o -o test_board_game

test_board_game.o: test_board_game.c board_game.h
	$(CC) $(CFLAGS) -c test_board_game.c

test: test_board_game
	./test_board_game

test-py: board_game
	python3 -m unittest -v test_fifteen

clean:
	rm -f *.o board_game test_board_game
