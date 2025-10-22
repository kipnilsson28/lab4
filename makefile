CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g

# make target executable
TARGET = scheduler

# the source files
SRCS = scheduler.c schedule.c
OBJS = scheduler.o schedule.o

# default to target
all: $(TARGET)

# link the object files to create executable
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

# Compile scheduler.c
scheduler.o: scheduler.c schedule.h
	$(CC) $(CFLAGS) -c scheduler.c

# Compile schedule.c
schedule.o: schedule.c schedule.h
	$(CC) $(CFLAGS) -c schedule.c

# then clean the build files
clean:
	rm -f $(OBJS) $(TARGET) output.txt

# Run
run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
