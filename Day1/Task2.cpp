#include <iostream>
#include <fstream>
#include <string>

int main() {
    std::ifstream file("rotacije.txt"); // file with input
    if (!file.is_open()) {
        std::cerr << "Can't open the file!" << std::endl;
        return 1;
    }

    int dial = 50; // starting position
    int zeroCount = 0;
    std::string line;

    while (std::getline(file, line)) {
        if (line.empty()) continue;

        char direction = line[0]; // L or R
        int distance = std::stoi(line.substr(1)); // num of clicks (changing the position of the dial)

        if (direction == 'L') {
            // Left rotation: each click decreases the dial by 1
            for (int i = 0; i < distance; i++) {
                dial--;
                if (dial < 0) dial = 99;
                if (dial == 0) zeroCount++;
            }
        } else if (direction == 'R') {
            // Right rotation: each click increases the dial by 1
            for (int i = 0; i < distance; i++) {
                dial++;
                if (dial > 99) dial = 0;
                if (dial == 0) zeroCount++;
            }
        } else {
            std::cerr << "Unknown rotation: " << line << std::endl;
            continue;
        }
    }

    file.close();

    std::cout << "Password (sum of passing the zero): " << zeroCount << std::endl;

    return 0;
}
