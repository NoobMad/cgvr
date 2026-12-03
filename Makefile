CXX = g++
CXXFLAGS = -std=c++14 -O2 -Wall -Iinclude -Iexternal/freeglut/include
LDFLAGS = -Lexternal/freeglut/lib -lfreeglut -lopengl32 -lglu32

SRCS = src/main.cpp \
       src/Camera.cpp \
       src/SunLight.cpp \
       src/SolarArray.cpp \
       src/CropSystem.cpp \
       src/Environment.cpp \
       src/ShadowMatrix.cpp \
       src/SimulationEngine.cpp \
       src/Dashboard.cpp

OBJS = $(SRCS:.cpp=.o)
TARGET = AgrivoltaicSimulator.exe

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) $(LDFLAGS) -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
