ProcSpace : vector.c utils.c generate.c update.c \
            render.c ProcSpace.c memory.c
	gcc \
	-lSDL2 -lm -Wall -ggdb \
	vector.c \
	utils.c \
	render.c \
	generate.c \
	update.c \
	ProcSpace.c \
	memory.c \
	-o ProcSpace 

clean : 
	rm ./ProcSpace
