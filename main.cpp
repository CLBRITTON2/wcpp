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
    if (flag == "-c") {
        std::error_code err;
        std::uintmax_t fileSize = std::filesystem::file_size(filePath, err);
        if (err) {
            std::cerr << "Failed to stat: " << fileName << '\n';
        }
        std::cout << fileSize << ' ' << fileName << '\n';
        return 0;
    } else if (flag == "-l") {
        std::size_t lineCount = 0;
        if (filePath.empty()) {
            std::cout << lineCount << ' ' << fileName << '\n';
            return 0;
        }
        std::ifstream input(filePath);
        if (!input) {
            std::cerr << "Failed to open file: " << fileName << '\n';
            return 1;
        }
        // Read one character at a time from file stream buffer and count '\n'
        lineCount = std::count(std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>(), '\n');
        std::cout << lineCount << ' ' << fileName << '\n';
        return 0;
    } else if (flag == "-w") {
        std::size_t wordCount = 0;
        if (filePath.empty()) {
            std::cout << wordCount << ' ' << fileName << '\n';
            return 0;
        }
        // Bench marked against reading a buffer char by char and this is faster
        // I was able to beat this at 500mb+ by reading 8kb chunks at a time char by char but the extra code isn't worth it
        std::ifstream input(filePath);
        if (!input) {
            std::cerr << "Failed to open file: " << fileName << '\n';
            return 1;
        }
        std::string word;
        while (input >> word) {
            wordCount++;
        }
        std::cout << wordCount << ' ' << fileName << '\n';
        return 0;
    } else if (flag == "-m") {
        std::size_t charCount = 0;
        if (filePath.empty()) {
            std::cout << charCount << ' ' << fileName << '\n';
            return 0;
        }
        std::ifstream input(filePath);
        if (!input) {
            std::cerr << "Failed to open file: " << fileName << '\n';
            return 1;
        }
        char c;
        // Function call overhead isn't ideal here for large files
        while (input.get(c)) {
            // Count if not a UTF-8 continuation byte
            // 0xC0 = 11000000 in binary
            // 0x80 = 10000000 in binary
            // (uc & 0xC0) masks the top two bits of uc to determine whether this is the start of a character or continuation byte
            unsigned char uc = static_cast<unsigned char>(c);
            if ((uc & 0xC0) != 0x80) {
                ++charCount;
            }
        }
        std::cout << charCount << ' ' << fileName << '\n';
        return 0;
    }
    // No flags will print lines, words, bytes
    // for now... Do nothing if no flags
    return 0;
}
