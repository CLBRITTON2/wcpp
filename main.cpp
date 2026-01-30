#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <filesystem>
#include <iterator>
#include <unordered_set>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Invalid arg expected program [option]... [file]...\n";
        return 1;
    }

    const std::unordered_set<std::string> validFlags = {"-c", "-l", "-w"};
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
        std::uintmax_t fileSize = std::filesystem::file_size(filePath);
        std::cout << fileSize << ' ' << fileName << '\n';
        return 0;
    } else if (flag == "-l") {
        std::size_t lineCount = 0;
        if (filePath.empty()) {
            std::cout << lineCount << ' ' << fileName << '\n';
            return 0;
        }
        std::ifstream input(filePath);
        // Read one character at a time from file stream buffer and count '\n'
        lineCount = std::count(std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>(), '\n');
        input.close();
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
        std::string word;
        while (input >> word) {
            ++wordCount;
        }
        input.close();
        std::cout << wordCount << ' ' << fileName << '\n';
        return 0;
    }
    // No flags will print lines, words, bytes
    // for now... Do nothing if no flags
    return 0;
}
