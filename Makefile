CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g

TARGET = ent
OBJ = ent.o bigint.o

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) -o $(TARGET) $(OBJ)

ent.o: ent.c bigint.h types.h
	$(CC) $(CFLAGS) -c ent.c

bigint.o: bigint.c bigint.h types.h
	$(CC) $(CFLAGS) -c bigint.c

clean:
	rm -f $(OBJ) $(TARGET)
