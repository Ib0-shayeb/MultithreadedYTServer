# Multithreaded C++ HTTP Server

A lightweight, high-performance HTTP server built from scratch in C++. It uses POSIX sockets for network communication and a custom thread pool to handle concurrent client connections efficiently without the overhead of spawning a new thread for every request.

---

## Features

*   **Custom Thread Pool:** Pre-spawns worker threads based on the system's hardware concurrency, keeping the main thread free to rapidly accept new connections.
*   **Concurrency Safe:** Utilizes `std::mutex` and `std::condition_variable` to safely manage the task queue across multiple workers.
*   **Robust Network Utilities:** Includes custom `recv_all` and `send_all` functions to ensure full payload delivery, and safely parses incoming data until the HTTP header terminator (`\r\n\r\n`) is reached.
*   **Graceful Shutdown:** Catches `SIGINT` (Ctrl+C) to safely close the server socket and clean up running threads.
*   **Address Reuse:** Configured with `SO_REUSEADDR` and `SO_REUSEPORT` to prevent "Address already in use" errors during rapid restarts.

---

## Project Structure

*   **`server.cpp`**: The main entry point. Sets up the TCP socket, binds to the specified IP, initializes the thread pool, and loops infinitely to accept incoming client connections.
*   **`ThreadPool.cpp`**: Implements the worker threads and task queue. Workers sleep when idle and are woken up via condition variables when a new socket is ready to be handled.
*   **`net_utils.cpp`**: Contains helper functions for socket read/write operations and HTTP header parsing.
*   **`http_client_handler.cpp`**: Contains the core logic for processing an accepted client socket, reading the request, and returning a basic `HTTP 200 OK` plaintext response.

---

## Requirements

*   A C++11 (or higher) compatible compiler (e.g., `g++`, `clang++`)
*   A POSIX-compliant operating system (Linux, macOS) for socket and threading libraries.

---

## Compilation

```
make
```
---

## Run && Testing

```
./server 127.0.0.1
```

### Testing

In order to test the server try using the bash commands:

```
for i in {1..10}; do curl -s http://127.0.0.1:3500 & done
```

```
ab -n 10000 -c 100 http://127.0.0.1:3500/
```
### Benchmarking

Tested locally against the loopback interface (`127.0.0.1:3500`) serving a static `text/plain` response with `Connection: close` and `Content-Length` headers.

**Environment & Build**
- Tool: `wrk` (4 threads, 200 concurrent connections, 30s duration)
- Flags: `g++ -Wall -Wextra -std=c++17 -pthread -DNDEBUG`

**Results**
| Metric | Value |
| :--- | :--- |
| **Throughput** | **51,060 – 51,498 req/sec** |
| **Average Latency** | **1.72 – 1.90 ms** |
| **Total Requests (30s)** | **~1.54 million** |
| **Socket Errors** | **0** |