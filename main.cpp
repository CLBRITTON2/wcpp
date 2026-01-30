#include <cstdint>
#include <iostream>
#include <filesystem>
#include <unordered_set>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Invalid arg expected program [option]... [file]...\n";
        return 1;
    }

    std::unordered_set<std::string> validFlags = {"-c"};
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

    std::filesystem::path filePath = std::filesystem::path(fileName);
    std::uintmax_t fileSize = std::filesystem::file_size(filePath);
    std::cout << fileSize << ' ' << fileName << '\n';
    return 0;
}
