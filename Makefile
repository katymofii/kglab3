CXX = clang++
CC = clang
CXXFLAGS = -std=c++17 -O2 -Wall -Iinclude -I/opt/homebrew/include
CFLAGS = -O2 -Iinclude
LDFLAGS = -L/opt/homebrew/lib -lglfw -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo

SRCS_CPP = main.cpp src/Shader.cpp src/Camera.cpp src/Texture.cpp src/Mesh.cpp src/SolarSystem.cpp
OBJS = $(SRCS_CPP:.cpp=.o) src/glad.o
TARGET = solar_system

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET) $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

src/glad.o: src/glad.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
