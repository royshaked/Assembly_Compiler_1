CC = gcc
CFLAGS = -Wall -ansi -pedantic
TARGET = assembler
OBJS = main.o utils.o pre_assembler.o first_pass.o second_pass.o

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

main.o: main.c globals.h utils.h
	$(CC) $(CFLAGS) -c main.c

utils.o: utils.c utils.h globals.h
	$(CC) $(CFLAGS) -c utils.c

pre_assembler.o: pre_assembler.c globals.h utils.h
	$(CC) $(CFLAGS) -c pre_assembler.c

first_pass.o: first_pass.c globals.h utils.h
	$(CC) $(CFLAGS) -c first_pass.c

second_pass.o: second_pass.c globals.h utils.h
	$(CC) $(CFLAGS) -c second_pass.c

clean:
	rm -f $(OBJS) $(TARGET) *.am *.ob *.ent *.ext

.PHONY: clean
