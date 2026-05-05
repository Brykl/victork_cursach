CC = gcc
CFLAGS = -Wall -Wextra -std=c99

TARGET = temp_stats
SRC = src/main.c src/parse_csv.c src/stats_functions.c
INC_PATH = ./inc/

all:
	$(CC) $(CFLAGS) -Iinc $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)

rebuild: clean all
