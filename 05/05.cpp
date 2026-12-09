#include "../input.hpp"
#include <iostream>
#include <map>
#include <numeric>
#include <ranges>
#include <regex>
#include <set>
#include <sstream>
#include <string>
#include <string_view>

using namespace std;
// [9] [*9] [/2] [1->9] [oct] [bksp]
struct Node {
    enum Kind { NUM,
                MUL,
                DIV,
                REPLACE,
                OCT,
                BKSP } kind;
    int value;
    int replaces;
};

int limit(int prev, int next) {
    if (next > 9999)
        return prev;

    return next;
}

int processNode(int value, Node &node) {
    switch (node.kind) {
    case Node::NUM: {
        return limit(value, value * 10 + node.value);
    }
    case Node::MUL: {
        return limit(value, value * node.value);
    }
    case Node::DIV: {
        if (value < 1)
            return 0;
        return limit(value, value / node.value);
    }
    case Node::REPLACE: {
        string s = to_string(value);
        replace(s.begin(), s.end(), '0' + node.value, '0' + node.replaces);
        return limit(value, stoi(s));
    }
    case Node::OCT: {
        stringstream ss;
        ss << oct << value;
        int oct_to_dec;
        ss >> dec >> oct_to_dec;
        return limit(value, oct_to_dec);
    }
    case Node::BKSP: {
        if (value < 1)
            return 0;
        return limit(value, value / 10);
    }
    default:
        throw invalid_argument("Unexpected Kind");
    }
}

void processAll(int value, vector<Node> &nodes, set<int> &results, set<int> &visited) {
    for (auto &node : nodes) {
        int next = processNode(value, node);
        results.insert(next);
        if (visited.insert(next).second)
            processAll(next, nodes, results, visited);
    }
}

int main(int argc, char **argv) {
    string sequence = readFile(resolveInput(argc, argv, "05"));
    vector<Node> nodes;

    for (const auto word : views::split(sequence, ' ')) {
        string_view token(word);
        // cout << token << endl;
        if (token.length() == 3) {
            nodes.push_back({Node::NUM, token[1] - '0', 0});
        } else if (token == "[oct]") {
            nodes.push_back({Node::OCT, 0, 0});
        } else if (token == "[bksp]") {
            nodes.push_back({Node::BKSP, 0, 0});
        } else if (token[1] == '*') {
            nodes.push_back({Node::MUL, token[2] - '0', 0});
        } else if (token[1] == '/') {
            nodes.push_back({Node::DIV, token[2] - '0', 0});
        } else {
            nodes.push_back({Node::REPLACE, token[1] - '0', token[4] - '0'});
        }
    }

    for (auto const &node : nodes) {
        cout << "node " << node.kind << " value " << node.value << " replaces " << node.replaces << endl;
    }

    int n = nodes.size();
    // Problem 1
    // set<int> results;
    // for (int i = 0; i < n; ++i) {
    //     results.insert(processNode(0, nodes[i]));

    //     for (int j = 0; j < n; ++j) {
    //         results.insert(processNode(processNode(0, nodes[i]), nodes[j]));

    //         for (int k = 0; k < n; ++k) {
    //             results.insert(processNode(processNode(processNode(0, nodes[i]), nodes[j]), nodes[k]));
    //         }
    //     }
    // }
    // cout << "sum " << accumulate(results.begin(), results.end(), 0) << endl;

    // Problem 2
    set<int> results;
    set<int> visited{0};
    processAll(0, nodes, results, visited);
    cout << "part 2 sum " << accumulate(results.begin(), results.end(), 0) << endl;
}