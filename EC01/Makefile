SHELL = cmd
CXX = g++
CXXFLAGS = -std=c++17 -Wall
LDFLAGS = -lopengl32 -lglu32 -lglfw3 -lgdi32
SRC_DIR = src
BUILD_DIR = build
TARGET = $(BUILD_DIR)/main.exe

SRCS = $(wildcard $(SRC_DIR)/*.cpp)
OBJS = $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SRCS))

.PHONY: all clean run

all: $(BUILD_DIR) $(TARGET)

$(BUILD_DIR):
	if not exist $(BUILD_DIR) mkdir $(BUILD_DIR)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $@ $(LDFLAGS)

run: $(TARGET)
	$(TARGET)

clean:
	if exist $(BUILD_DIR) rmdir /s /q $(BUILD_DIR)
