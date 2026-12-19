CC = gcc
CFLAGS = -Wall -Wextra -std=gnu11
TARGET = nstool
SRCS = main.c ui.c namespace.c

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) -o $@ $(SRCS)

run: $(TARGET)
	sudo ./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean
