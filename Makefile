.PHONY: clean

CXX      = g++-14
CXXH     = g++-14 -std=c++20 -fmodules-ts -c -x c++-system-header
CXXFLAGS = -std=c++20 -fmodules-ts -Wall -g -O0
LDFLAGS  = -lX11

HEADERS  = iostream utility memory algorithm iomanip ctime cstdlib set fstream map vector sstream string
SOURCES  = block.cc block-impl.cc board.cc board-impl.cc player.cc player-impl.cc window.cc window-impl.cc graphics.cc print.cc print-impl.cc  main.cc
OBJECTS  = $(SOURCES:.cc=.o)
EXEC     = biquadris

all: headers $(EXEC)

$(EXEC): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(OBJECTS) -o $(EXEC) $(LDFLAGS)
	rm -rf gcm.cache

%.o: %.cc
	$(CXX) $(CXXFLAGS) -c $< -o $@


headers:
	$(CXXH) $(HEADERS)

clean:
	rm -f $(EXEC) $(OBJECTS)
	rm -rf gcm.cache
