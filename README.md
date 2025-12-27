# Parallel Data Compression and Decompression Using OpenMP

## Overview
This project implements parallel data compression and decompression algorithms using OpenMP for parallel processing. The implementation leverages multi-threading to improve performance on multi-core systems. The compression uses zlib library for data compression/decompression.

## Features
- Parallel compression using OpenMP and zlib
- Parallel decompression using OpenMP and zlib
- Chunk-based processing for efficient parallelization
- Support for binary file operations

## Requirements
- C++ compiler with OpenMP support (GCC, Clang, or MSVC)
- OpenMP library
- zlib library (libz)
- Make (optional, for building)

## Installation of Dependencies

### Linux (Ubuntu/Debian)
```bash
sudo apt-get install libz-dev
```

### Windows (MinGW)
```bash
# Download zlib from http://www.zlib.net/ or use vcpkg
vcpkg install zlib
```

### macOS
```bash
brew install zlib
```

## Compilation

### Using G++ (Linux/Mac)
```bash
g++ -fopenmp compressor.c -o compressor -lz
g++ -fopenmp decompressor.c -o decompressor -lz
```

### Using G++ (Windows with MinGW)
```bash
g++ -fopenmp compressor.c -o compressor.exe -lz
g++ -fopenmp decompressor.c -o decompressor.exe -lz
```

### Using MSVC (Windows)
```bash
cl /openmp /EHsc compressor.c /Fe:compressor.exe /link zlib.lib
cl /openmp /EHsc decompressor.c /Fe:decompressor.exe /link zlib.lib
```

### Using Clang
```bash
clang++ -fopenmp compressor.c -o compressor -lz
clang++ -fopenmp decompressor.c -o decompressor -lz
```

## Usage

### Compression
The compressor reads from `input.txt` and writes to `output.bin`. Make sure `input.txt` exists in the same directory.

```bash
./compressor
```

Or on Windows:
```bash
compressor.exe
```

**Note:** To change input/output filenames, modify the `main()` function in `compressor.c`:
```cpp
std::string inputFileName = "input.txt";  // Change this
std::string outputFileName = "output.bin"; // Change this
```

### Decompression
The decompressor reads from `output.bin` and writes to `output2.txt`. Make sure `output.bin` exists (created by the compressor).

```bash
./decompressor
```

Or on Windows:
```bash
decompressor.exe
```

**Note:** To change input/output filenames, modify the `main()` function in `decompressor.c`:
```cpp
std::string inputFileName = "output.bin";  // Change this
std::string outputFileName = "output2.txt"; // Change this
```

## How It Works

### Compression Process
1. Reads the entire input file into memory
2. Divides the file into 1024-byte chunks
3. Uses OpenMP to compress chunks in parallel using zlib's deflate algorithm
4. Writes compressed chunks to output file (with critical section for thread safety)

### Decompression Process
1. Reads the entire compressed file into memory
2. Divides the compressed file into 1024-byte chunks
3. Uses OpenMP to decompress chunks in parallel using zlib's inflate algorithm
4. Writes decompressed chunks to output file (with critical section for thread safety)

## Project Structure
```
.
├── compressor.c          # Compression implementation (C++)
├── decompressor.c        # Decompression implementation (C++)
└── README.md            # This file
```

## Performance
The parallel implementation provides significant speedup compared to sequential processing, especially on multi-core systems. Performance gains depend on:
- Number of CPU cores
- Input file size
- Compression ratio achieved by zlib

## Notes
- Ensure your system has OpenMP support enabled
- The number of threads can be controlled via the `OMP_NUM_THREADS` environment variable:
  ```bash
  export OMP_NUM_THREADS=4  # Linux/Mac
  set OMP_NUM_THREADS=4     # Windows
  ```
- For best performance, set the number of threads equal to the number of CPU cores
- The chunk size is fixed at 1024 bytes - this can be modified in the code if needed
- File paths are currently hardcoded in the `main()` function

## Troubleshooting

### Compilation Errors
- **Missing zlib**: Install zlib development libraries (see Installation section)
- **OpenMP not found**: Ensure your compiler supports OpenMP (GCC 4.2+, Clang 3.8+, MSVC 2005+)

### Runtime Errors
- **File not found**: Ensure input files exist in the same directory as the executable
- **Permission denied**: Check file permissions for read/write access

## Author
MUHAMAD HAZAMI BIN JAMIL
