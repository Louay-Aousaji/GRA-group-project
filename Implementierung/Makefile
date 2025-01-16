CC = gcc
CFLAGS = -O3 -std=gnu11 -g -msse4.1 -pthread -Wall -Wextra -pedantic
LDFLAGS = -lrt -lm
#for windows: CFLAGS = -O3 -std=gnu11 -g -msse4.1 -Wall -Wextra -pedantic -static
SRC = main.c gammaCorr.c
TARGET = run

.PHONY: all install clean

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $@ $^

install: $(TARGET)
	cp $(TARGET) /usr/local/bin/

clean:
	rm -f $(TARGET) *.ppm

# for windows : @if exist $(TARGET).exe del $(TARGET).exe   *.ppm
