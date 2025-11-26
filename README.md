# Multi-Threaded FTDI Scope Data Collector

## Command
```
scope start, sampleTime=1ms, wait=5s, stop
```

## Build Instructions

### Windows (MSYS2 MinGW64)
```bash
cd scope-multithreading
make
./build/scopeScope.exe
```

## Multi-Threading Architecture

- **Timer Thread**: Counts down from 5s to 0s, prints every second
- **Main Thread**: Collects FTDI data every 1ms, displays scrolling output
- **Synchronization**: Two mutexes (cout_mx for console, data_mx for data buffer)

## Features

- Thread-safe console output
- Real-time data display (scrolling every 100ms)
- Simulation mode if FTDI device unavailable
- Cross-platform support

## Documentation

- UML Diagrams: `docs/uml/`
  - Class Diagram
  - Activity Diagram  
  - Sequence Diagram
  - Deployment Diagram

## Files
```
scope-multithreading/
├── src/
│   ├── scopeMain.cpp
│   ├── scopeTimer.h/.cpp
│   ├── scopeDataCollector.h/.cpp
│   └── ftd2xx.h
├── build/
│   └── scopeScope.exe
├── docs/
│   └── uml/
├── Makefile
└── README.md
```

## Expected Output
```
=== Multi-Threaded FTDI Scope ===
Running on Windows

Command: scope start, sampleTime=1ms, wait=5s, stop

[scope] FTDI device opened successfully
[scope] Starting data collection (sample every 1ms)
[timer] 5 s left
[scope] Sample #   100: 0x3a (58)
[timer] 4 s left
[scope] Sample #   200: 0x7f (127)
...
[timer] done
[scope] Data collection complete

=== Collection Complete ===
Total samples collected: 5000
```

## Requirements Met

✅ Multi-threaded implementation (Timer + Collector threads)  
✅ FTDI reading with 1ms sample rate  
✅ 5-second countdown timer  
✅ Scrolling terminal data display  
✅ Thread-safe synchronization  
✅ Command: scope start, sampleTime=1ms, wait=5s, stop
