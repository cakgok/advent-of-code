#include <iostream>
#include <fstream>
#include <array>
#include <algorithm>

int main() {
    std::ifstream file("input.txt");

    int x;
    std::array<std::pair<int,int>, 1000> arr;
    for(int i = 0; i < 1000; i++) {
        arr[i].second = i;
    }

    while (file >> x) {
        arr[x].first++;
    }

    file.close();
    std::sort(arr.begin(), arr.end(), std::greater<>());

    int big = arr[0].second * arr[1].second * arr[2].second;

    int idx = 0;
    for(int i = 0; i < 1000; i++) {
        if(arr[i].first == 0) {
            idx = i - 1;
            break;
        }
    }

    int small = arr[idx].second * arr[idx-1].second * arr[idx-2].second;

    std::cout << big << ' ' << small << '\n';

    return 0;
}
