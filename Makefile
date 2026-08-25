CXX = g++
CXXFLAGS = -O2 -std=c++17 -Wall

SRCS = main.cpp \
       index/Index.cpp \
       storage/Storage.cpp \
       db/Database.cpp \
       commands/CommandProcessor.cpp

TARGET = minidb.exe

all: $(TARGET)

$(TARGET):
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

clean:
	del /q $(TARGET) 2>nul
