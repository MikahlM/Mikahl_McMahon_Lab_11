CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17

TARGET = Matrix_opp_app

SOURCE = Matrix_opp.cpp

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CXX) $(CXXFLAGS) $(SOURCE) -o $(TARGET)

clean:
	rm -f $(TARGET)
