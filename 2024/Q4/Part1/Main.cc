#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>

using namespace std;

vector<int> nails;

int min() {
    int min = INT32_MAX;
    for (int i : nails) {
        if (i < min) {
            min = i;
        }
    }
    return min;
}

int hammer() {
    int m = min();
    int total = 0;
    for (int i : nails) {
        total += i - m;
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
    while (getline(file, line)) {
        nails.push_back(stoi(line));
    }
    cout << hammer() << endl;
    return 0;
}