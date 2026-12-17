# Compiler to be used.
# Although the variable is named CXX (conventionally used for C++),
# gcc is the GNU C compiler.
CXX := gcc

# Compiler flags:
# -Wall   : Enable most common compiler warnings.
# -Wextra : Enable additional compiler warnings.
# -O2     : Enable level-2 compiler optimizations.
CXXFLAGS := -Wall -Wextra -O2

# Name of the final executable.
TARGET := tictacktoe

# Find all C source files (*.c) in the current directory.
# wildcard is a GNU Make function.
SRC := $(wildcard *.c)

# Generate corresponding object file names.
# For example: main.c -> main.o, test.c -> test.o
OBJ := $(SRC:.c=.o)


# Default target:
# Build the executable whenever 'make' is executed.
#
# $(TARGET) : $(OBJ)
#   The executable depends on all object files.
#
# $@ : Automatic variable representing the target (basic).
# $^ : Automatic variable representing all prerequisites (object files).
$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^


# Pattern rule:
# Specifies how to compile any .c source file into a .o object file.
#
# $< : Automatic variable representing the first prerequisite (source file).
# $@ : Automatic variable representing the target (object file).
#
# Example:
# gcc -Wall -Wextra -O2 -c main.c -o main.o
%.o: %.c
	$(CXX) $(CXXFLAGS) -c $< -o $@


# Declare clean as a phony target.
# This ensures that Make executes the clean recipe even if a file
# named 'clean' happens to exist in the directory.
.PHONY: clean

# Remove all generated object files and the executable.
clean:
	rm -f $(OBJ) $(TARGET)
