#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>

using namespace std;

vector<vector<int> > grid;

bool up(int i, int j) {
    return i - 1 >= 0 && grid[i][j] == grid[i - 1][j];
}

bool down(int i, int j) {
    return i + 1 < int(grid.size()) && grid[i][j] == grid[i + 1][j]; 
}

bool left(int i, int j) {
    return j - 1 >= 0 && grid[i][j] == grid[i][j - 1];
}

bool right(int i, int j) {
    return j + 1 < int(grid[0].size()) && grid[i][j] == grid[i][j + 1];
}

bool all_same(int i, int j) {
    return up(i, j) && down(i, j) && left(i, j) && right(i, j);
}

int layer() {
    vector<pair<int, int> > idcs;
    for (size_t i = 0; i < grid.size(); i++) {
        for (size_t j = 0; j < grid[i].size(); j++) {
            if (grid[i][j] != 0 && all_same(i, j)) {
                idcs.push_back(make_pair(i, j));
            }
        }
    }
    for (pair<int, int>& p : idcs) {
        grid[p.first][p.second]++;
    }
    //cout << idcs.size() << endl;
    return idcs.size();
}

int sum() {
    int total = 0;
    for (size_t i = 0; i < grid.size(); i++) {
        for (size_t j = 0; j < grid[i].size(); j++) {
            total += grid[i][j];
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
    while (getline(file, line)) {
        vector<int> v;
        for (char& c : line) {
            if (c == '#') {
                v.push_back(1);
            } else {
                v.push_back(0);
            }
        }
        grid.push_back(v);
    }
    while (layer() > 0);
    cout << sum() << endl;
    return 0;
}