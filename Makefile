CXX      := clang++
CXXFLAGS := -std=c++20 -Wall -Wextra -Isrc -I/opt/homebrew/Cellar/raylib/6.2/include
LDFLAGS  := -L/opt/homebrew/Cellar/raylib/6.2/lib -lraylib \
            -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo

SRCS := $(wildcard src/*.cpp)
OBJS := $(SRCS:.cpp=.o)
TARGET := family_fighter

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) $(LDFLAGS) -o $@

src/%.o: src/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)