CC     = gcc
CFLAGS = -std=c11 -Wall -Wextra
SRCS   = main.c commands.c store.c
HDRS   = store.h commands.h

inventory: $(SRCS) $(HDRS)
	$(CC) $(CFLAGS) $(SRCS) -o inventory -lm
