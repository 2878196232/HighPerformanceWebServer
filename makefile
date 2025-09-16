CXX = g++
CXXFLAGS = -g -O0 -pthread -Iinclude

SRC_NET     = $(wildcard src/net/*.cpp)
SRC_REACTOR = $(wildcard src/reactor/*.cpp)
SRC_CORE    = $(wildcard src/core/*.cpp)
SRC_UTIL    = $(wildcard src/util/*.cpp)
SRC_APP     = $(wildcard app/*.cpp)

all: client echoServer

client: examples/client.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@

echoServer: examples/echoServer.cpp $(SRC_NET) $(SRC_REACTOR) $(SRC_CORE) $(SRC_UTIL) $(SRC_APP)
	$(CXX) $(CXXFLAGS) $^ -o $@

clean:
	rm -f client echoServer
