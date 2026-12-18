# COMP 205 - Project 4: Student Records and Grading System
#   make        -> builds ./grades
#   make clean  -> removes object files and the executable
#                  (the data file students.txt is kept)

CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
TARGET   = grades
OBJS     = main.o menu.o student.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

main.o: main.cpp student.h menu.h
	$(CXX) $(CXXFLAGS) -c main.cpp

menu.o: menu.cpp menu.h student.h
	$(CXX) $(CXXFLAGS) -c menu.cpp

student.o: student.cpp student.h
	$(CXX) $(CXXFLAGS) -c student.cpp

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
