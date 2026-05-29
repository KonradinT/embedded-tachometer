CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra

TARGET = test_suite
OBJ = speedcalc.o test.o

$(TARGET): $(OBJ)
	$(CXX) $(OBJ) -o $(TARGET)

test: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJ) $(TARGET)
