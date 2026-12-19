CXX = g++
CXXFLAGS = -Wall -Wextra -O3 -g -std=c++17 -pthread -DNDEBUG

all: server

server: server.cpp net_utils.cpp net_utils.h http_client_handler.cpp http_client_handler.h thread_pool.cpp thread_pool.h
	$(CXX) $(CXXFLAGS) server.cpp net_utils.cpp http_client_handler.cpp thread_pool.cpp -o server

clean:
	rm -f server