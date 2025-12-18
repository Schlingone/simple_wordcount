
CC		= gcc	# compiler used
CFLAGS	= -Wall -Wextra -pedantic -std=c17

SRC		= main.c wc.c	# source files
OBJ 	= $(SRC:.c=.o)	

# default build
simplewc: $(OBJ)
# create shell cmd
	$(CC) $(CFLAGS) -o $@ $(OBJ) 

%.o: %.c wc.h	# pattern matching: .c + header -> .o 
	$(CC) $(CFLAGS) -c $< -o $@

# clean files
clean:
	rm -f $(OBJ) simplewc