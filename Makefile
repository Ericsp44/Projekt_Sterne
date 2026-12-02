CC     = gcc
OUTDIR = build
TARGET = $(OUTDIR)/out
SRC    = $(wildcard src/*.c)
HDR    = $(wildcard include/*.h)
CFLAGS = -Wall -Wextra -Iinclude

all: $(TARGET)

$(TARGET): $(SRC) $(HDR) | $(OUTDIR)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

$(OUTDIR):
	mkdir -p $(OUTDIR)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(OUTDIR)

.PHONY: all run clean