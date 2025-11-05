CC = gcc
CFLAGS = -Wall -O2
TARGET = my_tokenizer

$(TARGET):  my_tokenizer.c
	$(CC) $(CFLAGS) -o $(TARGET)  my_tokenizer.c -lm

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
