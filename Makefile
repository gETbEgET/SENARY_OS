CC = gcc
CFLAGS = -Wall -Wextra -I. -std=c99

SRC = kernel/logic_gate.c \
      kernel/hypercube.c \
      kernel/hepta_cell.c \
      kernel/vertex_routing.c

OBJ = $(SRC:.c=.o)

TEST_SRC = test_hepta_cell.c
TEST_EXE = test_hepta_cell.exe

all: $(TEST_EXE)

$(TEST_EXE): $(OBJ) $(TEST_SRC)
	$(CC) $(CFLAGS) -o $@ $(TEST_SRC) $(OBJ)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TEST_EXE)
