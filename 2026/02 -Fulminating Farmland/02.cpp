#include <fstream>
#include <iostream>
#include <unordered_map>

int main() {
    std::ifstream file("input.txt");
    std::string in;

    file >> in;
    file.close();

    std::unordered_map<int, int> color;
    color['r'] = 1;
    color['o'] = 2;
    color['y'] = 3;
    color['g'] = 4;
    color['b'] = 5;
    color['v'] = 6;

    int sum = 0;
    char curr = 'r';
    for(char c: in) {
        if(c == curr) {
            sum += 6;
        } else {
            sum += (color[c] - color[curr] + 6) % 6;
            curr = c;
        }
    }

    std::cout << sum << '\n';

    std::unordered_map<int, int> freq;
    for(char c: in) freq[c]++;
    std::string sorted;
    sorted.append(freq['r'], 'r');
    sorted.append(freq['v'], 'v');
    sorted.append(freq['b'], 'b');
    sorted.append(freq['g'], 'g');
    sorted.append(freq['y'], 'y');
    sorted.append(freq['o'], 'o');

    sum = 0;
    curr = 'r';
    for(char c: sorted) {
        if(c == curr) {
            sum += 6;
        } else {
            sum += (color[c] - color[curr] + 6) % 6;
            curr = c;
        }
    }

    std::cout << sum << '\n';
}
