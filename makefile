SRC_DIRS := . ./Geometry ./IO ./Math ./Rendering ./World
CPP_FILES := $(foreach dir, $(SRC_DIRS), $(wildcard $(dir)/*.cpp))
ASM_SRC_FILES := $(foreach dir, $(SRC_DIRS), $(wildcard $(dir)/*.asm))
vpath %.asm $(SRC_DIRS)
LDFLAGS := -lpthread
CXXFLAGS := -g -pg -mavx -mfma -O3 -std=c++23 -I./Geometry -I./IO -I./Math -I./Rendering -I./World
ASM_CXXFLAGS := -S $(CXXFLAGS)

CPP_OBJ_FILES := $(patsubst ./%,build/%,$(CPP_FILES:.cpp=.o))
CPP_DEP_FILES := $(CPP_OBJ_FILES:.o=.d)
OBJ_FILES := $(addprefix build/,$(notdir $(ASM_SRC_FILES:.asm=.o)))

test: build/path_tracer.bin makefile
	./build/path_tracer.bin

build: build/path_tracer.bin

gdb: build/path_tracer.bin
	gdb ./build/path_tracer.bin

build/path_tracer.bin: $(CPP_OBJ_FILES) $(OBJ_FILES)
	mkdir -p build
	g++ -pg $^ $(LDFLAGS) -o $@

build/%.o: %.cpp
	mkdir -p $(dir $@)
	g++ $(CXXFLAGS) -MMD -MP -c $< -o $@

build/%.o: %.asm
	mkdir -p build
	nasm -f elf64 $< -o $@

-include $(CPP_DEP_FILES)

clean:
	rm -f $(CPP_OBJ_FILES) $(CPP_DEP_FILES) $(OBJ_FILES) build/path_tracer.bin