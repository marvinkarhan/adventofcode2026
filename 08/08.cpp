#include "../input.hpp"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <map>
#include <ostream>
#include <regex>
#include <string>
#include <vector>

using namespace std;
// On each step N (starting with N=1),
// find the N letters that start from the Nth letter in the string,
// and copy those letters in the reverse order to the end of the string.
// So, step 1 would use just the first letter of the string,
// step 2 would use the 2 letters starting with the 2nd letter in the string,
// step 3 would use the 3 letters starting with the 3rd letter in the string,
// and so on.

// For example, suppose you had the following situation:

// Seed: abcde
// Password start: 60
// Password length: 8

// Seed: rqfdhsgw
// Password start: 1298
// Password length: 16

int64_t findN(int64_t pos) {
    if (pos < 1) {
        return 0; 
    }

    // Reverse Gausche Summenformel
    double wurzel = sqrt(1.0 + 8.0 * static_cast<long double>(pos));
    double n = (-1.0 + wurzel) / 2.0;

    return static_cast<int64_t>(ceil(n));
}

int main(int argc, char **argv) {
    vector<string> lines = readLines(resolveInput(argc, argv, "01"));

    smatch m;
    regex seedRegex(R"(\w+$)");
    regex_search(lines[0], m, seedRegex);
    string seed = m[0].str();
    regex numberRegex(R"(\d+)");
    regex_search(lines[1], m, numberRegex);
    int64_t start = stoi(m[0].str());
    // Part 2
    start += 100000000000000;
    regex_search(lines[2], m, numberRegex);
    int len = stoi(m[0].str());
    cout << "seed " << seed << " start " << start << " length " << len << endl;

    // Part 1
    // int n = 0;
    // string part;
    // while (seed.length() < (start + len)) {
    //     part = seed.substr(n, n+1);
    //     reverse(part.begin(), part.end());
    //     // cout << part << endl;
    //     seed += part;
        
    //     n++;
    // }
    // cout << seed.substr(start-1, len) << endl;

    // Part 2
    // abcde
    // abcde a cb edc caed ebcae cdebca accdebc deaccdeb bedeaccdeacbedeaccdceacbedeacc
    // dceacbed
    // d = 3 -> 9 -> 14 -> 21 -> 29 -> 33 -> 38 -> 43 -> 48 -> 54 -> 59 -> 66
    int64_t seedLength = seed.length();
    string goal;
    for (int i = 0; i < len; i++) {
        int64_t pos = start + i;
        while (pos > seedLength) {
            int64_t n = findN(pos - seedLength);
            int64_t lenBeforeN = seedLength + (n - 1) * n / 2;
            int64_t offset = pos - lenBeforeN - 1;
            pos = 2 * n - 1 - offset;
        }
        goal += seed[pos - 1];
    }
    cout << goal << endl;

    return 0;
}