#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>

using namespace std;

int index_of(string s, char c) {
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] == c) {
            return i;
        }
    }
    return -1;
}

int count_words(vector<string>& words, string& inscrip) {
    int count = 0;
    for (size_t i = 0; i < inscrip.size() - 1; i++) {
        if (i != inscrip.size() - 2) {
            string three = inscrip.substr(i, 3);
            for (string s : words) {
                if (s == three) {
                    count++;
                }
            }
        }
        string two = inscrip.substr(i, 2);
        for (string s : words) {
            if (s == two) {
                count++;
            }
        }
    }
    return count;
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
    string inscrip;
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
            inscrip += line;
        }
    }
    cout << count_words(words, inscrip) << endl;
    return 0;
}