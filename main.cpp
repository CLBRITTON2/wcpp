#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <filesystem>
#include <iterator>
#include <system_error>
#include <unordered_set>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Invalid arg expected program [option]... [file]...\n";
        return 1;
    }

    const std::unordered_set<std::string> validFlags = {"-c", "-l", "-w", "-m"};
    std::string flag = "";
    std::string fileName = "";
    // if flag is passed validate it otherwise no args is all flags = true
    if (argv[1][0] == '-') {
        if (!validFlags.count(argv[1])) {
            std::cerr << "Unknown flag '" << argv[1] << "'\n";
            return 1;
        }
        flag = argv[1];
        if (argc < 3) {
            std::cerr << "Flag provided - missing filename\n";
            return 1;
        }
        fileName = argv[2];
    } else {
        fileName = argv[1];
    }

    const std::filesystem::path filePath = std::filesystem::path(fileName);
    if (!std::filesystem::exists(filePath)) {
        std::cerr << "File not found: " << fileName << '\n';
        return 1;
    }

    std::error_code err;
    std::uintmax_t fileSize = std::filesystem::file_size(filePath, err);
    if (err) {
        std::cerr << "Failed to stat: " << fileName << '\n';
    }

    // Return early if file is empty
    if (fileSize == 0) {
        if (flag.empty()) {
            std::cout << "0 0 0 " << fileName << '\n';
            return 0;
        } else {
            std::cout << "0 " << fileName << '\n';
            return 0;
        }
    }

    if (flag == "-c") {
        std::cout << fileSize << ' ' << fileName << '\n';
        return 0;
    }

    std::ifstream input(filePath);
    if (!input) {
        std::cerr << "Failed to open file: " << fileName << '\n';
        return 1;
    }

    if (flag == "-l") {
        std::size_t lineCount = 0;
        // Read one character at a time from file stream buffer and count '\n'
        lineCount = std::count(std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>(), '\n');
        std::cout << lineCount << ' ' << fileName << '\n';
        return 0;
    } else if (flag == "-w") {
        std::size_t wordCount = 0;
        //TODO: look into replacing this with buffered reads similar to -m flag to avoid string allocations
        std::string word;
        while (input >> word) {
            wordCount++;
        }
        std::cout << wordCount << ' ' << fileName << '\n';
        return 0;
    } else if (flag == "-m") {
        // Read input stream in 8kb blocks or total bytes read if < 8192 to avoid function call overhead on each char
        // Is this any better than just reading the entire input to a string?
        std::size_t charCount = 0;
        char buffer[8192];
        while (input.read(buffer, sizeof(buffer)) || input.gcount()) {
            for (std::streamsize i = 0; i < input.gcount(); i++) {
                // Count if not a UTF-8 continuation byte
                // 0xC0 = 11000000 in binary
                // 0x80 = 10000000 in binary
                // (uc & 0xC0) masks the top two bits of uc to determine whether this is the start of a character or continuation byte
                unsigned char uc = static_cast<unsigned char>(buffer[i]);
                if ((uc & 0xC0) != 0x80) {
                    charCount++;
                }
            }
        }
        std::cout << charCount << ' ' << fileName << '\n';
        return 0;
    }
    // No flags will print lines, words, bytes
    // for now... Do nothing if no flags
    return 0;
}
