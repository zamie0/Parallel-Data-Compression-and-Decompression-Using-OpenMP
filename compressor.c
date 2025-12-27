#include <iostream>
#include <fstream>
#include <vector>
#include <omp.h>
#include <zlib.h>

void compressFile(const std::string& inputFileName, const std::string& outputFileName) {
    std::ifstream inputFile(inputFileName, std::ios::binary);
    if (!inputFile.is_open()) {
        std::cerr << "Error opening input file." << std::endl;
        return;
    }
    
    std::ofstream outputFile(outputFileName, std::ios::binary);
    if (!outputFile.is_open()) {
        std::cerr << "Error opening output file." << std::endl;
        inputFile.close();
        return;
    }
    
    // Get the size of the input file
    inputFile.seekg(0, std::ios::end);
    size_t fileSize = inputFile.tellg();
    inputFile.seekg(0, std::ios::beg);
    
    // Read the entire file into a buffer
    std::vector<char> buffer(fileSize);
    inputFile.read(buffer.data(), fileSize);
    
    // Use OpenMP to parallelize compression
    #pragma omp parallel
    {
        // Each thread works on a different chunk of the file
        #pragma omp for
        for (int i = 0; i < static_cast<int>(fileSize); i += 1024) {
            // Compress each chunk separately
            z_stream stream;
            stream.zalloc = Z_NULL;
            stream.zfree = Z_NULL;
            stream.opaque = Z_NULL;
            deflateInit(&stream, Z_BEST_COMPRESSION);
            
            int chunkSize = std::min(1024, static_cast<int>(fileSize - i));
            stream.avail_in = chunkSize;
            stream.next_in = reinterpret_cast<Bytef*>(buffer.data() + i);
            
            std::vector<char> compressedChunk(chunkSize * 2); // Just a rough estimate for the compressed size
            stream.avail_out = compressedChunk.size();
            stream.next_out = reinterpret_cast<Bytef*>(compressedChunk.data());
            
            deflate(&stream, Z_FINISH);
            deflateEnd(&stream);
            
            #pragma omp critical
            {
                // Write the compressed chunk to the output file
                outputFile.write(compressedChunk.data(), stream.total_out);
            }
        }
    }
    
    inputFile.close();
    outputFile.close();
}

int main() {
    std::string inputFileName = "input.txt";
    std::string outputFileName = "output.bin";
    compressFile(inputFileName, outputFileName);
    std::cout << "Compression complete. Output written to " << outputFileName << std::endl;
    return 0;
}
