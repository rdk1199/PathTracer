SRC_DIRS := . ./Geometry ./IO ./Math ./Rendering ./World
SRC_FILES := $(foreach dir, $(SRC_DIRS), $(wildcard $(dir)/*.cpp) $(wildcard $(dir)/*.h))
ASM_SRC_FILES := $(foreach dir, $(SRC_DIRS), $(wildcard $(dir)/*.asm))
vpath %.asm $(SRC_DIRS)
LDFLAGS := -lpthread
CXXFLAGS := -g -mavx -mfma -O3 -std=c++23 -I./Geometry -I./IO -I./Math -I./Rendering -I./World
ASM_CXXFLAGS := -S $(CXXFLAGS)

OBJ_FILES := $(addprefix build/,$(notdir $(ASM_SRC_FILES:.asm=.o)))

.PHONY: test build gdb clean

test: build/path_tracer.bin makefile
	./build/path_tracer.bin

build: build/path_tracer.bin

gdb: build/path_tracer.bin
	gdb ./build/path_tracer.bin

build/path_tracer.bin: $(SRC_FILES) $(OBJ_FILES)
	mkdir -p build
	g++ $(CXXFLAGS) $(SRC_FILES) $(OBJ_FILES) $(LDFLAGS) -o $@

build/%.o: %.asm
	mkdir -p build
	nasm -f elf64 $< -o $@

clean:
	rm -f build/*.o build/path_tracer.bin