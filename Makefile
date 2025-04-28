# Compiler
CXX = g++

# Compiler flags
CXXFLAGS = -g -Wall -std=c++17

# Target executable
TARGET = main

# Source files
SRCS = main.cpp readFile.cpp task.cpp stats.cpp vectorHelper.cpp FCFS.cpp RR.cpp STRF.cpp

# Object files
OBJS = $(SRCS:.cpp=.o)

# Default rule
all: $(TARGET)

# Rule to build the target
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

# Rule to build object files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean rule
clean:
	rm -f $(OBJS) $(TARGET)