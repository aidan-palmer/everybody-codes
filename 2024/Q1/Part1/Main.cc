#include <bits/stdc++.h>

using namespace std;

int count_potions(string& s) {
    int total = 0;
    for (char c : s) {
        switch (c) {
            case 'B':
                total++;
                break;
            case 'C':
                total += 3;
                break;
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