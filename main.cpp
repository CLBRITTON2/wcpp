#include <cctype>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <filesystem>
#include <system_error>
#include <unordered_set>

constexpr std::size_t BUFFER_SIZE = 8192;

int main(int argc, char* argv[]) {
    const std::unordered_set<std::string> validFlags = {"-c", "-l", "-w", "-m"};
    std::string flag = "";
    std::string fileName = "";

    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        if (arg[0] == '-') {
            if (!validFlags.count(arg)) {
                std::cerr << "Unknown flag '" << arg << "'\n";
                return 1;
            }
            if (!flag.empty()) {
                std::cerr << "Multiple flags not supported\n";
                return 1;
            }
            flag = arg;
        } else {
            fileName = arg;
        }
    }

    bool useStdin = fileName.empty();

    std::uintmax_t fileSize = 0;

    if (!useStdin) {
        const std::filesystem::path filePath(fileName);
        if (!std::filesystem::exists(filePath)) {
            std::cerr << "File not found: " << fileName << '\n';
            return 1;
        }
        std::error_code err;
        fileSize = std::filesystem::file_size(filePath, err);
        if (err) {
            std::cerr << "Failed to stat: " << fileName << '\n';
            return 1;
        }
        // Early return from empty file to avoid reading the file
        if (fileSize == 0) {
            if (flag.empty()) {
                if (fileName.empty()) {
                    std::cout << "0 0 0 \n";
                    return 0;
                } else {
                    std::cout << "0 0 0 " << fileName << '\n';
                    return 0;
                }
            } else {
                if (fileName.empty()) {
                    std::cout << "0 \n";
                    return 0;
                } else {
                    std::cout << "0 " << fileName << '\n';
                    return 0;
                }
            }
            return 0;
        }
        if (flag == "-c") {
            std::cout << fileSize << ' ' << fileName << '\n';
            return 0;
        }
    }

    std::istream* input;
    std::ifstream fileStream;
    if (useStdin) {
        input = &std::cin;
    } else {
        fileStream.open(fileName, std::ios::binary);
        if (!fileStream) {
            std::cerr << "Cannot open: " << fileName << '\n';
            return 1;
        }
        input = &fileStream;
    }

    std::size_t byteCount = 0;
    std::size_t lineCount = 0;
    std::size_t wordCount = 0;
    std::size_t charCount = 0;
    bool scanningWord = false;

    bool countBytes = flag.empty() || flag == "-c";
    bool countLines = flag.empty() || flag == "-l";
    bool countWords = flag.empty() || flag == "-w";
    bool countChars = flag == "-m";

    // Evaluate data without putting it into a string or vector
    // This benchmarks faster but I'm not certain and need to look at memory
    // Just reading 8kb blocks at a time and counting based on flags
    // Much worse than MMF
    char buffer[BUFFER_SIZE];
    while (input->read(buffer, BUFFER_SIZE) || input->gcount()) {
        for (std::streamsize i = 0; i < input->gcount(); i++) {
            byteCount++;
            unsigned char c = buffer[i];
            if (countLines && c == '\n') {
                lineCount++;
            }
            if (countWords) {
                if (std::isspace(c)) {
                    scanningWord = false;
                } else if (!scanningWord) {
                    wordCount++;
                    scanningWord = true;
                }
            }
            // Count if not a UTF-8 continuation byte
            // 0xC0 = 11000000 in binary
            // 0x80 = 10000000 in binary
            // (c & 0xC0) masks the top two bits of u to determine whether this is the start of a character or continuation byte
            if (countChars && (c & 0xC0) != 0x80) {
                charCount++;
            }
        }
    }

    // No switch statement - oh well
    if (flag == "-c") {
        if (fileName.empty()) {
            std::cout << byteCount << '\n';
        } else {
            std::cout << byteCount << ' ' << fileName << '\n';
        }
    } else if (flag == "-l") {
        if (fileName.empty()) {
            std::cout << lineCount << '\n';
        } else {
            std::cout << lineCount << ' ' << fileName << '\n';
        }
    } else if (flag == "-w") {
        if (fileName.empty()) {
            std::cout << wordCount << '\n';
        } else {
            std::cout << wordCount << ' ' << fileName << '\n';
        }
    } else if (flag == "-m") {
        if (fileName.empty()) {
            std::cout << charCount << '\n';
        } else {
            std::cout << charCount << ' ' << fileName << '\n';
        }
    } else {
        if (fileName.empty()) {
            std::cout << lineCount << ' ' << wordCount << ' ' << byteCount << '\n';
        } else {
            std::cout << lineCount << ' ' << wordCount << ' ' << byteCount << ' ' << fileName << '\n';
        }
    }
    return 0;
}
