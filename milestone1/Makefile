CC = gcc-15
CFLAGS = -O3
LDFLAGS = -lm
TARGET = advection
SRCS = advection.c timer.c

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) $(LDFLAGS) -o $(TARGET)

run-800: $(TARGET)
	mkdir -p 800x800
	./$(TARGET) 800 1.0 1.0 1.0 1.0

run-1600: $(TARGET)
	mkdir -p 1600x1600
	./$(TARGET) 1600 1.0 1.0 1.0 1.0

run-3200: $(TARGET)
	mkdir -p 3200x3200
	./$(TARGET) 3200 1.0 1.0 1.0 1.0

run-6400: $(TARGET)
	mkdir -p 6400x6400
	./$(TARGET) 6400 1.0 1.0 1.0 1.0

run-all: run-800 run-1600 run-3200 run-6400

clean:
	rm -f $(TARGET)
	rm -rf 800x800 1600x1600 3200x3200 6400x6400

.PHONY: all clean run-800 run-1600 run-3200 run-6400 run-all
