CC = gcc
CFLAGS = -Wall -Wextra -std=gnu11
TARGET = nstool
SRCS = main.c ui.c namespace.c

all: $(TARGET)

$(TARGEV): $(SRCS)
	$(CC) $(CFLAGS) -o $@ $(SRCS)

run: $(TARGET)
	sudo ./$(TARGET)

clean:
	rm -f $(TARGEV)

.PHONY: all run clean
