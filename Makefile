CXX = g++
CXXFLAGS = -std=c++17 -O2 -pthread -Wall -Isrc
SRCDIR = src
BUILDDIR = build

LDFLAGS = -pthread -L. -lftd2xx
TARGET = $(BUILDDIR)/scopeScope.exe

SOURCES = $(SRCDIR)/scopeMain.cpp $(SRCDIR)/scopeTimer.cpp $(SRCDIR)/scopeDataCollector.cpp
OBJECTS = $(BUILDDIR)/scopeMain.o $(BUILDDIR)/scopeTimer.o $(BUILDDIR)/scopeDataCollector.o

all: $(BUILDDIR) $(TARGET)

$(BUILDDIR):
	mkdir -p $(BUILDDIR)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

$(BUILDDIR)/%.o: $(SRCDIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILDDIR)

.PHONY: all clean
