#include <iostream>
#include <fstream>
#include <string>

int main() {
    std::ifstream file("rotacije.txt"); // file with rotation instructions
    if (!file.is_open()) {
        std::cerr << "Can't open the file!" << std::endl;
        return 1;
    }

    int dial = 50; // starting position for the dial
    int zeroCount = 0;
    std::string line;

    while (std::getline(file, line)) {
        if (line.empty()) continue;

        char direction = line[0]; // lef or right rotation
        int distance = std::stoi(line.substr(1)); // number of clicks...
        //i used module logic for counting 
        if (direction == 'L') {
            dial = (dial - distance) % 100;
            if (dial < 0) dial += 100; // mod for negative val
        } else if (direction == 'R') {
            dial = (dial + distance) % 100;
        } else {
            std::cerr << "Unknown rotation: " << line << std::endl;
            continue;
        }

        if (dial == 0) zeroCount++;
    }

    file.close();

    std::cout << "Password (number of times on zero): " << zeroCount << std::endl;

    return 0;
}
