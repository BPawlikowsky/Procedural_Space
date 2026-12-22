.PHONY: clean test_runner
CC      = gcc
CFLAGS  = -Wall -Wextra -Wpointer-arith -Wstrict-prototypes \
          -Wtautological-unsigned-zero-compare \
					-Wpedantic -Wformat=2\
          -Wtautological-type-limit-compare -g
LDLIBS  = -lSDL2 -lm
TEST_FLAGS =  -fsanitize=address
DEPS = src/vector.c \
	src/utils.c \
	src/memory.c \
	src/render.c \
	src/generate.c \
	src/update.c \
	src/logger.c \
	src/gamelog.c \
	src/transform2d.c
TEST_FILES = src/tests/test_memory.c src/tests/test_update.c src/tests/expect.c

ProcSpace : src/vector.c src/utils.c src/generate.c src/update.c \
            src/render.c src/ProcSpace.c src/memory.c src/logger.c src/gamelog.c
	${CC} src/ProcSpace.c ${DEPS} ${LDLIBS} ${CFLAGS} -o ProcSpace 

clean : 
	rm -f ./ProcSpace ./test_runner \
	&& rm -rf ./ProcSpace.dSYM ./test_runner.dSYM

test_runner : src/tests/test_runner.c ${TEST_FILES}
	${CC} ${DEPS} ${TEST_FILES} src/tests/test_runner.c \
	${LDLIBS} ${CFLAGS} ${TEST_FLAGS} -o test_runner

test : test_runner
	./test_runner