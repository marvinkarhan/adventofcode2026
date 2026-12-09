
#include "../input.hpp"
#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;

bool completes(string testSeq, int start, string seq) {
    int len = testSeq.length();
    for (int i = start; i < seq.length(); i += len) {
        for (int j = 0; j < len && i + j < seq.length(); j++) {
            // cout << "compare " << testSeq[j] << " != " << seq[i + j] << endl;
            if (seq[i + j] != '?') {
                if (testSeq[j] == '?') {
                    testSeq[j] = seq[i + j];
                } else if (testSeq[j] != seq[i + j]) {
                    // cout << "compare " << testSeq[j] << " != " << seq[i + j] << endl;
                    return false;
                }
            }
        }
    }
    return true;
}

int getLen(string sequence) {
    // cout << sequence << endl;
    int first = sequence.find_first_not_of('?');
    if (first == -1) return 1;
    int last = sequence.find_last_not_of('?');
    // cout << "first " << first << " last " << last << endl;

    int len = 1;

    while (first + len - 1 <= last) {
        // cout << "first+len " << (first + len) << " len " << len << endl;
        string testSeq = sequence.substr(first, len);

        // cout << "testSeq " << testSeq << endl;
        if (completes(testSeq, first, sequence)) {
            return len;
        }
        len++;
    }
    return 0;
}

int main(int argc, char **argv) {
    // vector<string> sequences;
    string sequence;
    for (const string &line : readLines(resolveInput(argc, argv, "04"))) {
        if (!line.empty())
            // sequences.push_back(line);
            sequence += line;
    }

    int sum = 0;
    // for (auto const &sequence : sequences)
        sum += getLen(sequence);
    cout << "sum " << sum << endl;

    return 0;
}