TARGET = Crash_Tech_exe

CC = gcc
CFLAGS = -Wall -Wextra -g -MMD -MP
LDFLAGS = -lm

SRCS = Programme.c FonctionsTab.c FonctionsAge.c FonctionsVictimes.c FonctionsVehicules.c FonctionsAVL.c Programme_Crash_Data.c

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
