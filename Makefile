object_files  = complex.o mandelbrot.o main.o


CFLAGS    = -lSDL3 -lm -I$(INCLUDE) 
#CFLAGS	 += -fsanitize=address
CFLAGS	 += -g -O0


BUILD	  := $(abspath build/)
INCLUDE	  := $(abspath include/)
SRC		  := $(abspath src/)
OBJ		  := $(foreach file,$(object_files), $(BUILD)/$(file) )
BIN		  := $(abspath frac)


.PHONY: all run


all: $(OBJ)
	 $(CC) $(CFLAGS) $^ -o $(BIN)


$(BUILD)/%.o: $(SRC)/%.c
	$(CC) -c $(CFLAGS) $< -o $@


$(BUILD):
	mkdir -p $(BUILD)

run: all
	$(BIN)


clean:
	rm $(BUILD)/*.o
	rm $(BIN)
