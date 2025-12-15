#include <bits/stdc++.h>

using namespace std;

int count_x(string& s) {
    int total = 0;
    for (char c : s) {
        if (c == 'x') {
            total++;
        }
    }
    return total;
}

int count_potions(string& s) {
    int total = 0;
    for (size_t i = 0; i < s.size() - 1; i += 3) {
        string p = s.substr(i, 3);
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
        int x = count_x(p);
        switch (x) {
            case 0:
                total += 6;
                break;
            case 1:
                total += 2;
                break;
        }
        //cout << total << endl;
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