CC      = gcc
CFLAGS  = -Wall -Wextra -Wpointer-arith -Wstrict-prototypes \
          -Wtautological-unsigned-zero-compare \
					-Wpedantic -fsanitize=address \
          -Wtautological-type-limit-compare -g
LDLIBS  = -lSDL2 -lm
DEPS = vector.c \
	utils.c \
	render.c \
	generate.c \
	update.c \
	memory.c \
	logger.c 
TEST_FILES = tests/test_memory.c

ProcSpace : vector.c utils.c generate.c update.c \
            render.c ProcSpace.c memory.c logger.c
	${CC} ProcSpace.c ${DEPS} ${LDLIBS} ${CFLAGS} -o ProcSpace 

clean : 
	rm ./ProcSpace

tests : tests/test_memory.c
	${CC} ${DEPS} ${TEST_FILES} tests/test_runner.c ${LDLIBS} ${CFLAGS} -o test_runner
test :
	./test_runner