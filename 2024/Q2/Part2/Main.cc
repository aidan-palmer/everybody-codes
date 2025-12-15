#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <set>

using namespace std;

int index_of(string s, char c) {
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] == c) {
            return i;
        }
    }
    return -1;
}

int count_words(vector<string>& words, vector<string>& inscrip) {
    set<size_t> idx;
    for (string ins : inscrip) {
        for (size_t i = 0; i < ins.size() - 1; i++) {
            for (string s : words) {
                int n = s.size();
                if (n + i <= ins.size()) {
                    string a = ins.substr(i, n);
                    string rev = a;
                    reverse(rev.begin(), rev.end());
                    if (a == s || rev == s) {
                        //cout << s << endl;
                        for (size_t j = i; j < n + i; j++) {
                            idx.insert(j);
                        }
                    }
                }
            }
        }
    }

    return idx.size();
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
    string token;
    vector<string> words;
    vector<string> inscrip;
    bool first = true;
    while (getline(file, line)) {
        if (first) {
            int col = index_of(line, ':');
            line = line.substr(col + 1);
            stringstream stream(line);
            while (getline(stream, token, ',')) {
                words.push_back(token);
            } 
            first = false;
        } else {
            inscrip.push_back(line);
        }
    }
    cout << count_words(words, inscrip) << endl;
    return 0;
}