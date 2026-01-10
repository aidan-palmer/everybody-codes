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

int max() {
    int m = -1;
    for (int i : nails) {
        if (i > m) {
            m = i;
        }
    }
    return m;
}

int hammer() {
    int mn = min();
    int mx = max();
    int min_sum = INT32_MAX;
    for (int i = mn; i <= mx; i++) {
        int sum = 0;
        for (int n : nails) {
            sum += abs(n - i);
        }
        if (sum < min_sum) {
            min_sum = sum;
        }
    }
    return min_sum;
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