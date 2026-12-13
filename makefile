.PHONY: clean test_runner
CC      = gcc
CFLAGS  = -Wall -Wextra -Wpointer-arith -Wstrict-prototypes \
          -Wtautological-unsigned-zero-compare \
					-Wpedantic -Wformat=2\
          -Wtautological-type-limit-compare -g
LDLIBS  = -lSDL2 -lm
TEST_FLAGS =  -fsanitize=address
DEPS = vector.c \
	utils.c \
	render.c \
	generate.c \
	update.c \
	memory.c \
	logger.c \
	gamelog.c
TEST_FILES = tests/test_memory.c

ProcSpace : vector.c utils.c generate.c update.c \
            render.c ProcSpace.c memory.c logger.c gamelog.c
	${CC} ProcSpace.c ${DEPS} ${LDLIBS} ${CFLAGS} -o ProcSpace 

clean : 
	rm -f ./ProcSpace ./test_runner \
	&& rm -rf ./ProcSpace.dSYM ./test_runner.dSYM

test_runner : tests/test_runner.c tests/test_memory.c
	${CC} ${DEPS} ${TEST_FILES} tests/test_runner.c \
	${LDLIBS} ${CFLAGS} ${TEST_FLAGS} -o test_runner

test : test_runner
	./test_runner