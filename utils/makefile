CC = gcc
CFLAGS = -Wall -Wextra -O2 -g

SRCS = $(wildcard *.c)
BINS = $(SRCS:.c=)

.PHONY: all clean

all: $(BINS)
	./material_test
	./process_material_test.sh material_test.gcode

%: %.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(BINS) *.gcode
