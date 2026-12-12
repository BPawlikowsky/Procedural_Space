CC      = gcc
CFLAGS  = -Wall -Wextra -Wpointer-arith -Wstrict-prototypes \
          -Wtautological-unsigned-zero-compare \
					-Wpedantic -fsanitize=address \
          -Wtautological-type-limit-compare -g
LDLIBS  = -lSDL2 -lm

ProcSpace : vector.c utils.c generate.c update.c \
            render.c ProcSpace.c memory.c logger.c
	${CC} \
	vector.c \
	utils.c \
	render.c \
	generate.c \
	update.c \
	ProcSpace.c \
	memory.c \
	logger.c \
	${LDLIBS} ${CFLAGS} -o ProcSpace 

clean : 
	rm ./ProcSpace
