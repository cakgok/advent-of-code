#include <fstream>
#include <iostream>
#include <vector>

int main() {
    std::ifstream file("input");

    std::vector<std::string> grid;
    std::string s;

    while(file >> s) {
        grid.push_back(s);
    }

    file.close();

    int rows = grid.size();
    int cols = grid[0].size();

    int res = 0;

    for(int r1 = 0; r1 < rows; r1++) {
        for(int c1 = 0; c1 < cols; c1++) {
            if(grid[r1][c1] != '#') continue;

            for(int c2 = c1 + 1; c2 < cols; c2++) {
                int r2 = r1 + c2 - c1;
                if(r2 >= rows) break;

                if(grid[r1][c2] != '#') continue;

                if(grid[r2][c1] == '#' && grid[r2][c2] == '#') res++;
            }
        }
    }

    std::cout << res << '\n';

    for(int r1 = 0; r1 < rows; r1++) {
        for(int c1 = 0; c1 < cols; c1++) {
            if(grid[r1][c1] != '#') continue;

            for(int r2 = r1 + 1; r2 < rows; r2++) {
                for(int c2 = c1 + 1; c2 < cols; c2++) {
                    if(grid[r2][c2] != '#') continue;

                    int dr = r2 - r1;
                    int dc = c2 - c1;

                    int r3 = r1 + dc;
                    int c3 = c1 - dr;

                    int r4 = r2 + dc;
                    int c4 = c2 - dr;

                    if(r3 < 0 || r4 < 0 || r2 >= rows || r4 >= rows ||
                        c3 < 0 || c4 < 0 || c3 >= cols || c4 >= cols) continue;

                    if(grid[r3][c3] == '#' && grid[r4][c4] == '#') res++;
                }
            }
        }
    }

    std::cout << res << '\n';
}
