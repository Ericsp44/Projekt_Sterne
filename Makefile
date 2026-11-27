CC     = gcc
OUTDIR = build
TARGET = $(OUTDIR)/display
SRC    = src/main.c

all: $(TARGET)

$(TARGET): $(SRC) | $(OUTDIR)
	$(CC) $(SRC) -o $(TARGET)

$(OUTDIR):
	mkdir -p $(OUTDIR)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(OUTDIR)

.PHONY: all run clean