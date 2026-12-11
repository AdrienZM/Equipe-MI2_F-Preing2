TARGET = Crash_Tech_exe

CC = gcc
CFLAGS = -Wall -Wextra -g -MMD -MP -I Fichiers_h
LDFLAGS = -lm

SRC_DIR = Fichiers_C
INC_DIR = Fichiers_h

SRCS = $(wildcard $(SRC_DIR)/*.c)

OBJS = $(SRCS:.c=.o)
DEPS = $(OBJS:.o=.d)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) -o $@ $^ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

-include $(DEPS)

clean:
	rm -f $(OBJS) $(DEPS)

fclean: clean
	rm -f $(TARGET)

re: fclean all

.PHONY: all clean fclean re
