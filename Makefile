CC = gcc
CFLAGS = -Iinclude -Wall -Wextra -Werror -std=c11

OBJS = main.o printbits.o numbers.o endianess.o
TARGET = bitwise

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET)

%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

main.o: include/krbits.h include/krbits.h
printbits.o: include/krbits.h
numbers.o: include/krbits.h
endianess.o: include/krbits.h

clean:
	rm -f $(OBJS)
