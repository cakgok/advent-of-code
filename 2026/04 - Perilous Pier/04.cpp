#include <fstream>
#include <iostream>

// fft???

int solve(std::string& s) {
    int n = s.size();

    for(int len = 1; len <= n; len++) {
        bool valid = true;

        std::string curr = s.substr(0, len);
        for(int i = len; i < n; i++) {
            if(s[i] == curr[i % len] || s[i] == '?') continue;
            else if(s[i] != '?' && curr[i % len] == '?') {
                curr[i % len] = s[i];
            }
            else {
                valid = false;
                break;
            }
        }

        if(valid) {
            return len;
        }
    }
    return n;
}

int main() {
    std::ifstream file("input");

    std::string s;

    int res = 0;
    while(file >> s) {
        res += solve(s);
    }

    std::cout << res << '\n';

    file.clear();
    file.seekg(0);

    std::string str;
    while(file >> s) {
        str += s;
    }

    res = solve(str);
    std::cout << res << '\n';

}
