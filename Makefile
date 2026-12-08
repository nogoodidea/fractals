object_files  = misc.o input.o color.o complex.o mandelbrot.o main.o 

CC		  = gcc
LD		  = ld	

CFLAGS    = -Werror -Wextra -Wall -pedantic -pedantic-errors
CFLAGS   += -lSDL3 -lm -I$(INCLUDE) --std=c99
#CFLAGS   += -pg
#CFLAGS	 += -fsanitize=address
CFLAGS	 += -O3


BUILD	  := $(abspath build/)
INCLUDE	  := $(abspath include/)
SRC		  := $(abspath src/)
OBJ		  := $(foreach file,$(object_files), $(BUILD)/$(file) )
BIN		  := $(abspath frac)


.PHONY: all run


all: $(BUILD) $(OBJ)
	 $(CC) $(CFLAGS) $(filter-out $<,$^) -o $(BIN)


$(BUILD)/%.o: $(SRC)/%.c 
	$(CC) -c $(CFLAGS) $< -o $@


$(BUILD):
	mkdir -p $(BUILD)

run: all
	$(BIN)

gdb: all
	gdb $(BIN)

clean:
	rm $(BUILD)/*.o
	rm $(BIN)
