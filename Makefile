CC = gcc
CFAGS = -Wall -Wextra -g 
SRC = src/main.c 
TARGET = sysmon

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET):wq
