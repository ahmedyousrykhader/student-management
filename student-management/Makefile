CXX      ?= g++
CC       ?= gcc
CXXFLAGS ?= -std=c++17 -Wall -Wextra -O2
INC      := -Ithird_party

TARGET := sms
OBJS   := build/main.o build/Database.o build/sqlite3.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET)

build/main.o: src/main.cpp src/Database.h src/Student.h | build
	$(CXX) $(CXXFLAGS) $(INC) -c src/main.cpp -o $@

build/Database.o: src/Database.cpp src/Database.h src/Student.h | build
	$(CXX) $(CXXFLAGS) $(INC) -c src/Database.cpp -o $@

build/sqlite3.o: third_party/sqlite3.c | build
	$(CC) -O2 $(INC) -c third_party/sqlite3.c -o $@

build:
	mkdir -p build

clean:
	rm -rf build $(TARGET)
