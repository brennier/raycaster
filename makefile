CFLAGS = -O3 -std=c99 -Wall -pedantic
SOURCES = $(wildcard *.c)
OBJECTS = $(patsubst %.c,build/%.o,$(SOURCES))

# Use different linker libraries and output names depending on the OS
ifeq ($(OS),Windows_NT)
	LFLAGS = -lSDL3 -lopengl32 -lgdi32 -lwinmm
# Maybe add -mwindows later
	OUTPUT = raycaster.exe
else
	LFLAGS = -lSDL3 -lGL -lm -lpthread -ldl -lrt -lX11
	OUTPUT = raycaster
endif

${OUTPUT}: ${OBJECTS}
	@printf %s "Linking together the final executable..."
	@${CC} $^ -o $@ -L build ${LFLAGS} >/dev/null
	@echo sucessful!
	@echo ${OUTPUT} was sucessfully created!

build/%.o: %.c
	@mkdir -p build
	@printf %s "Compiling $(notdir $<) into object code..."
	@${CC} ${CFLAGS} -c $< -o $@ -I build
	@echo sucessfull!

clean:
	@echo Cleaning up build files and executables...
	@rm -rf build ${OUTPUT}
