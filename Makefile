
# Variables
PYTHON = python3
PIP = pip
C_COMPILER = gcc
C_FLAGS = -o

# Files
C_SOURCES = main.c
EXECUTABLE = main
HEADER = model.h

# Default target
all: $(EXECUTABLE)

# Run the C model
run: $(EXECUTABLE)
	./$(EXECUTABLE)

# Train the Python model and generate the C header
$(HEADER): train.py
	$(PYTHON) train.py

# Compile the C code
$(EXECUTABLE): $(C_SOURCES) $(HEADER)
	$(C_COMPILER) $(C_FLAGS) $(EXECUTABLE) $(C_SOURCES) -lm

# Clean up
clean:
	rm -f $(EXECUTABLE) $(HEADER)
