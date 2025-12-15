#include <bits/stdc++.h>

using namespace std;

bool has_x(string& s) {
    for (char c : s) {
        if (c == 'x') {
            return true;
        }
    }
    return false;
}

int count_potions(string& s) {
    int total = 0;
    for (size_t i = 0; i < s.size() - 1; i += 2) {
        string p = s.substr(i, 2);
        for (char c : p) {
            switch (c) {
                case 'B':
                    total++;
                    break;
                case 'C':
                    total += 3;
                    break;
                case 'D':
                    total += 5;
                    break;
            }
        }
        if (!has_x(p)) {
            total += 2;
        }
        
    }
    return total;
} 

int main(int argc, char **argv) {
    if (argc != 2) {
        cerr << "Incorrect usage\n";
        return 1;
    }
    fstream file(argv[1]);
    if (!file) {
        cerr << "Error: file not found.\n";
        return 2;
    }
    string line;
    int total = 0;
    while (getline(file, line)) {
        total += count_potions(line);
    }
    cout << total << endl;
    return 0;
}