CC      = gcc
CFLAGS  = -std=c99 -Wall -Wextra -Iinclude
SRC     = main.c $(wildcard src/*.c)
OBJ     = $(patsubst %.c,obj/%.o,$(notdir $(SRC)))

ifeq ($(OS),Windows_NT)
    EXE = snoopy.exe
    RM  = del /Q /F
    OBJ_CLEAN = obj\*.o
else
    EXE = snoopy
    RM  = rm -f
    OBJ_CLEAN = obj/*.o
endif

vpath %.c src .

.PHONY: all run clean test

all: $(EXE)

$(EXE): $(OBJ)
	$(CC) $(OBJ) -o $@

obj/%.o: %.c | obj
	$(CC) $(CFLAGS) -c $< -o $@

obj:
	mkdir obj

run: all
	./$(EXE)

TEST_SRC = tests/test_logique.c tests/console_factice.c $(filter-out src/console.c src/affichage.c src/menu.c src/jeu.c,$(wildcard src/*.c))

test:
	$(CC) $(CFLAGS) $(TEST_SRC) -o test_logique
	./test_logique

clean:
	-$(RM) $(OBJ_CLEAN) $(EXE) test_logique test_logique.exe
