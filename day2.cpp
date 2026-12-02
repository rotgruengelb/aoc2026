#include <iostream>
#include <string>
#include <algorithm>
#include <deque>
#include <vector>
#include <print>

using namespace std;

namespace {
    constexpr std::string ORDER = "roygbv";

    int get_seq_index(const char c) {
        return ORDER.find(c);
    }
}

int main() {
    int pos = 0;

    cout << "Paste input:" << endl;
    string str;
    cin >> str;

    vector chars(str.begin(), str.end());

    for (char &c: chars) {
        const int pos_in_seq = pos % 6;
        const int target = get_seq_index(c);

        const int delta = target - pos_in_seq;

        int gamma;

        if (delta <= 0) {
            gamma = delta + 6;
        } else {
            gamma = delta;
        }

        pos += gamma;

        cout << pos << endl;
    }

    string optimal_seq;

    for (int i = 0; i < ranges::count(chars, ORDER[0]); i++) {
        optimal_seq.append("r");
    }
    for (int i = 0; i < ranges::count(chars, ORDER[5]); i++) {
        optimal_seq.append("v");
    }
    for (int i = 0; i < ranges::count(chars, ORDER[4]); i++) {
        optimal_seq.append("b");
    }
    for (int i = 0; i < ranges::count(chars, ORDER[3]); i++) {
        optimal_seq.append("g");
    }
    for (int i = 0; i < ranges::count(chars, ORDER[2]); i++) {
        optimal_seq.append("y");
    }
    for (int i = 0; i < ranges::count(chars, ORDER[1]); i++) {
        optimal_seq.append("o");
    }

    cout << optimal_seq.c_str() << endl;

    return 0;
}
