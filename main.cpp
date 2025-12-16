#include <iostream>
#include <fstream>
#include <unordered_map>
#include <vector>

std::unordered_map<std::string, std::vector<std::byte>> dictToMap(std::string dictName) {
    std::ifstream dict(dictName);

    std::string word;
    std::unordered_map<std::string, std::vector<std::byte>> map;
    for (int i = 0; dict >> word; i++) {
        map[word] = {std::vector(static_cast<char*>(static_cast<void*>(i)))}; // the problem is here, probably when the char* becomes a vector
    }

    return map;
}

int main(int argc, char** argv) {
    if (argc < 3) {
        std::cout << "ct85: missing operand" << std::endl;
        return 0;
    }

    std::string inputName = std::string(argv[1]);
    std::ifstream input(inputName);

    std::string outputName = std::string(argv[2]);
    std::ofstream output(outputName);

    auto dictMap = dictToMap("english.dict");

    std::string word;
    while (input >> word) {
        output << word << ';';
    }

    for (const auto& it : dictMap) {
        std::cout << it.first << ' ' << static_cast<int>(it.second[0]) << std::endl;
    }

    return 0;
}
