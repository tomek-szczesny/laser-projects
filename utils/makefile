CC = gcc
CFLAGS = -Wall -Wextra -O2 -g

SRCS = $(wildcard *.c)
BINS = $(SRCS:.c=)

.PHONY: all clean

all: $(BINS)
	./material_cut_test
	./process_material_cut_test.sh material_cut_test.gcode
	./material_engrave_test
	./process_material_engrave_test.sh material_engrave_test.gcode

%: %.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(BINS) *.gcode
