#include <fstream>
#include <iostream>
#include <unordered_map>
#include <vector>
#include <sstream>
#include <chrono>
#include <bitset>

inline int calc(int value1, int value2, const std::string& op) {
    switch(op[0]) {
        case 'A': return value1 & value2;  // AND
        case 'O': return value1 | value2;  // OR
        case 'X': return value1 ^ value2;  // XOR
        default: return value1;
    }
}

int getValue(std::string reg, std::unordered_map<std::string, int>& values, 
            std::unordered_map<std::string, std::tuple<std::string, std::string, std::string>>& instructions) {
    if(values.contains(reg)) return values[reg];

    auto [reg1, op, reg2] = instructions[reg];    
    int value1 = getValue(reg1, values, instructions);
    int value2 = getValue(reg2, values, instructions);
    return values[reg] = calc(value1, value2, op); 
}

void compare(unsigned long long expected, unsigned long long actual) {
    std::cout << "Comparing results bit by bit:\n";
    std::cout << "Bit\tExpected\tActual\tMatch?\n";
    std::cout << std::string(40, '-') << "\n";
    
    bool found_first_mismatch = false;
    for(int i = 0; i < 45; i++) {
        bool exp_bit = (expected >> i) & 1;
        bool act_bit = (actual >> i) & 1;
        bool matches = exp_bit == act_bit;
        
        if(!matches && !found_first_mismatch) {
            found_first_mismatch = true;
            std::cout << ">>> ";
        } else {
            std::cout << "    ";
        }
        
        std::cout << std::setw(2) << i << "\t"
                  << exp_bit << "\t\t"
                  << act_bit << "\t"
                  << (matches ? "✓" : "×") << "\n";
    }
}

unsigned long long simulateCircuit(
    const std::unordered_map<std::string, int>& inits,
    std::unordered_map<std::string, std::tuple<std::string, std::string, std::string>> instructions) {
    
    // Only keep x and y values from inits
    std::unordered_map<std::string, int> values;
    for (const auto& [key, value] : inits) {
        if (key[0] == 'x' || key[0] == 'y') {
            values[key] = value;
        }
    }
    
    std::vector<int> z(50);
    for(auto& [key, _] : instructions) {
        int val = getValue(key, values, instructions);
        if(key[0] == 'z') {
            int loc = std::stoi(key.substr(1));
            z[loc] = val;
        }
    }

    // Convert to number
    unsigned long long result = 0;
    for(int i = z.size() - 1; i >= 0; i--) {
        result = (result << 1) | z[i];
    }
    return result;
}

int main() {
    auto start = std::chrono::high_resolution_clock::now();
    std::ifstream file("input.txt");
    std::string line;
    bool parsingInits = true;
    
    std::unordered_map<std::string, int> inits;
    std::unordered_map<std::string, std::tuple<std::string, std::string, std::string>> instructions;
    while(std::getline(file, line)) {
        if(line.empty()) {
            parsingInits = false;
            continue;
        }
        if(parsingInits) {
            std::string init = line.substr(0, 3);
            int result = std::stoi(line.substr(5));
            inits[init] = result;
        }
        else {
            std::istringstream iss(line);
            std::string token;
            std::vector<std::string> tokens;
            while(std::getline(iss, token, ' ')) {
                tokens.push_back(token);
            }
            instructions[tokens[4]] = std::make_tuple(tokens[0], tokens[1], tokens[2]);
        }  
    }

    std::vector<int> z(50), x(50), y(50);
    for(auto& [key, value] : instructions) {
        int val = getValue(key, inits, instructions);
        if(key[0] == 'z') {
            int loc = std::stoi(key.substr(1));
            z[loc] = val;
        }
    }

    for(auto& [key, value] : inits) {
        if(key[0] == 'x') {
            int loc = std::stoi(key.substr(1));
            x[loc] = value;
        }
        else if(key[0] == 'y') {
            int loc = std::stoi(key.substr(1));
            y[loc] = value;
        }
    }

    unsigned long long result = 0;
    unsigned long long x_val = 0;
    unsigned long long y_val = 0;
    for(int i = z.size() - 1; i >= 0; i--) {
       result = (result << 1) | z[i];
        x_val = (x_val << 1) | x[i];
        y_val = (y_val << 1) | y[i];
    }
    auto end = std::chrono::high_resolution_clock::now();
    std::cout << "Execution Time: " << std::chrono::duration_cast<std::chrono::microseconds>(end - start).count() << "uS" << std::endl;
    std::cout << "Part 1 Result: " << result << std::endl;
    std::cout << std::endl;

    // Part 2 
    // so, x0/y0 is a half adder
    // rest is full adder
    // 1. z01 to z44 should be returned with an XOR. (except last bit)
    // This finds 3 z registers that are not calculated with an XOR
    // Then we need 3 XOR operations that are not ouputting to these z registers (but they should)  

    for(auto [key, instruction] : instructions) {
        auto [reg1, op, reg2] = instruction;    
        if(key[0] == 'z') {
            if(op != "XOR" and std::stoi(key.substr(1)) != 45) {
                std::cout << key << " " << reg1 << " " << op << " " << reg2 << std::endl;
            }
        }
        
    }
    
    // NOW:
    // Skip any XOR operations where inputs are x,y pairs (they are the first stage of the adder)
    // Skip any XOR operations that output to z addresses (they represent the actual bit)
    // Any other XOR is mixed with the gates we found in the first stage

    std::cout << std::endl;
    for(auto [key, instruction] : instructions) {
        auto [reg1, op, reg2] = instruction;    

        if(op == "XOR" && (reg1[0] == 'x' && reg2[0] == 'y') || (reg1[0] == 'y' && reg2[0] == 'x')) continue;
        else if(op == "XOR" && key[0] == 'z') continue;
        else if(op == "XOR")
            std::cout << key << " " << reg1 << " " << op << " " << reg2 << std::endl;
    }

    // z39 <- rvd OR wrj
    // z17 <- qjg AND jjf
    // z10 <- x10 AND y10

    // vcf <- kck XOR skm
    // fhg <- jjf XOR qjg
    // tnc <- kmh XOR mnd

    // Some manaul labour now
    // These are our known swaps
    // Checking the full input we can infer vcf is around 10th bit, fhg is around 17th bit, tnc is around 39th bit
    // So we can swap these around and see the result
    // Obviously, XOR's should point to the z registers.
    
    // The swaps are going to be different for different inputs.
    std::vector<std::pair<std::string, std::string>> swaps = {
        {"vcf", "z10"},
        {"fhg", "z17"},
        {"tnc", "z39"},
        // Need one more pair
    };

    auto swapped_instructions = instructions;

    // Apply all swaps
    for (const auto& [from, to] : swaps) {
        // Save original instructions before swap
        auto from_inst = swapped_instructions[from];
        auto to_inst = swapped_instructions[to];
        
        // Do the swap using saved copies
        swapped_instructions[to] = from_inst;
        swapped_instructions[from] = to_inst;
    }

    // One more swap is needed now
    // We can simulate the circuit to find where it breaks
    
    unsigned long long expected = x_val + y_val;
    unsigned long long actual = simulateCircuit(inits, swapped_instructions);
    compare(expected, actual);
    
    std::cout << "Expected: " << expected << std::endl;
    std::cout << "Actual: " << actual << std::endl;

    // We can now see that circuit breaks at but 35.
    // Looking at it X35,y35 AND and XOR operations are mixed.
    // Swap them and cehck if the result is correct.
    swaps.push_back({"fsq", "dvb"});

    swapped_instructions = instructions;
    for (const auto& [from, to] : swaps) {
        auto from_inst = swapped_instructions[from];
        auto to_inst = swapped_instructions[to];
        
        swapped_instructions[to] = from_inst;
        swapped_instructions[from] = to_inst;
    }

    actual = simulateCircuit(inits, swapped_instructions);
    compare(expected, actual);

    std::cout << std::endl;

    std::vector<std::string> results;
    for(auto swap: swaps) {
        results.push_back(swap.first);
        results.push_back(swap.second);
    }

    std::sort(results.begin(), results.end());
    for(auto result: results) {
        std::cout << result << ",";
    }

    return 0;
}
