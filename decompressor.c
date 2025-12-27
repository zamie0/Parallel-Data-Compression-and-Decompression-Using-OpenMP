#include <iostream>
#include <fstream>
#include <vector>
#include <omp.h>
#include <zlib.h>

void decompressFile(const std::string& inputFileName, const std::string& outputFileName) {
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
    
    // Get the size of the compressed input file
    inputFile.seekg(0, std::ios::end);
    size_t compressedFileSize = inputFile.tellg();
    inputFile.seekg(0, std::ios::beg);
    
    // Read the entire compressed file into a buffer
    std::vector<char> compressedBuffer(compressedFileSize);
    inputFile.read(compressedBuffer.data(), compressedFileSize);
    
    // Use OpenMP to parallelize decompression
    #pragma omp parallel
    {
        // Each thread works on a different part of the compressed file
        #pragma omp for
        for (int i = 0; i < static_cast<int>(compressedFileSize); i += 1024) {
            z_stream stream;
            stream.zalloc = Z_NULL;
            stream.zfree = Z_NULL;
            stream.opaque = Z_NULL;
            inflateInit(&stream);
            
            int chunkSize = std::min(1024, static_cast<int>(compressedFileSize - i));
            stream.avail_in = chunkSize;
            stream.next_in = reinterpret_cast<Bytef*>(compressedBuffer.data() + i);
            
            // Estimate the decompressed size based on the compressed size
            std::vector<char> decompressedChunk(chunkSize * 4); // Adjust the size based on the expected decompressed size
            stream.avail_out = decompressedChunk.size();
            stream.next_out = reinterpret_cast<Bytef*>(decompressedChunk.data());
            
            inflate(&stream, Z_FINISH);
            inflateEnd(&stream);
            
            #pragma omp critical
            {
                // Write the decompressed chunk to the output file
                outputFile.write(decompressedChunk.data(), stream.total_out);
            }
        }
    }
    
    inputFile.close();
    outputFile.close();
}

int main() {
    std::string inputFileName = "output.bin";
    std::string outputFileName = "output2.txt";
    decompressFile(inputFileName, outputFileName);
    std::cout << "Decompression complete. Output written to " << outputFileName << std::endl;
    return 0;
}
