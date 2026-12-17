# Compiler
CC = gcc

# Compiler flags
CFLAGS = -Wall -Wextra -O2

# Executable names
SERVER = server
CLIENT = client

# Default target
all: $(SERVER) $(CLIENT)

# Build server
$(SERVER): server.c
	$(CC) $(CFLAGS) server.c -o $(SERVER)

# Build client
$(CLIENT): client.c
	$(CC) $(CFLAGS) client.c -o $(CLIENT)

# Run server
run-server: $(SERVER)
	./$(SERVER)

# Run two clients locally (open two terminals)
run-client: $(CLIENT)
	./$(CLIENT)

# Remove generated executables
clean:
	rm -f $(SERVER) $(CLIENT)

# Declare targets that are not files
.PHONY: all clean run-server run-client