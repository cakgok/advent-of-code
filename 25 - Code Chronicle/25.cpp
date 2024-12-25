#include <fstream>
#include <iostream>
#include <vector>
#include <algorithm>

bool isLock(std::string& line) {
    for(char c: line) {
        if(c != '#') return false;
    }
    return true;
}

std::vector<int> parseGrid(std::vector<std::string>& grid) {
    std::vector<int> result(5, 0);
    for(int i = 0; i < grid.size(); i++) {
        for(int j = 0; j < 5; j++) {
            if(grid[i][j] == '#') result[j]++;
        }
    }
    return result;
}

int main() {
    std::ifstream file("input.txt");
    std::string line;
    
    std::vector<std::vector<int>> locks;
    std::vector<std::vector<int>> keys;

    while (std::getline(file, line)) {
        bool lock = isLock(line);
        std::vector<std::string> grid;
        for(int i = 0; i < 7; i++) {
            grid.push_back(line);
            std::getline(file, line);
        }
        if(lock) locks.push_back(parseGrid(grid));
        else keys.push_back(parseGrid(grid));
    }

    int result = 0;
    for(auto key: keys) {
        for(auto lock: locks) {
            bool valid = true;
            for(int i = 0; i < 5; i++) {
                if(key[i] + lock[i] > 7) {
                    valid = false;
                    break;
                }
            }
            if(valid) result++;
        }
    }
    std::cout << result << std::endl;

}