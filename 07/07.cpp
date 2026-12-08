#include "../input.hpp"
#include <iostream>
#include <map>
#include <regex>
#include <stdexcept>
#include <string>

using namespace std;

// delta regex: FG is -199,-31 from GTVN
struct DeltaGroup {
    enum { TARGET = 1,
           DX,
           DY,
           FROM };
};
const regex delta_re(R"(([A-Z]+).*?([-+]\d+),([-+]\d+).*?([A-Z]+))");

// pos regex: DFN is at 11974,11308
struct PosGroup {
    enum { NODE = 1,
           X,
           Y };
};
const regex pos_re(R"(([A-Z]+).*?(\d+),(\d+))");

// between regex: VM is between VKMW and MRQDJ
struct BetweenGroup {
    enum { MID = 1,
           FIRST,
           SECOND };
};
const regex between_re(R"(([A-Z]+) is between ([A-Z]+) and ([A-Z]+))");

struct Node {
    enum Kind { POS,
                DELTA,
                BETWEEN } kind;
    int x = 0, y = 0; // coordinates for POS, dx/dy for DELTA
    string from, first, second;
};

pair<int, int> handleNode(const string &name, const map<string, Node> &nodes) {
    const Node &node = nodes.at(name);
    switch (node.kind) {
    case Node::POS: {
        return {node.x, node.y};
    }
    case Node::DELTA: {
        pair<int, int> fromNode = handleNode(node.from, nodes);
        return {(fromNode.first + node.x), (fromNode.second + node.y)};
    }
    case Node::BETWEEN: {
        pair<int, int> betweenFirst = handleNode(node.first, nodes);
        pair<int, int> betweenSecond = handleNode(node.second, nodes);
        return {(betweenFirst.first + betweenSecond.first) / 2, (betweenFirst.second + betweenSecond.second) / 2};
    }
    default:
        return {0, 0};
    }
}

int main(int argc, char **argv) {
    map<string, Node> nodes;

    for (const string &line : readLines(resolveInput(argc, argv, "07"))) {
        if (line.empty())
            continue;

        smatch m;
        if (regex_match(line, m, delta_re)) {
            nodes[m[DeltaGroup::TARGET]] = {Node::DELTA, stoi(m[DeltaGroup::DX]), stoi(m[DeltaGroup::DY]), m[DeltaGroup::FROM], {}, {}};
        } else if (regex_match(line, m, pos_re)) {
            nodes[m[PosGroup::NODE]] = {Node::POS, stoi(m[PosGroup::X]), stoi(m[PosGroup::Y]), {}, {}, {}};
        } else if (regex_match(line, m, between_re)) {
            nodes[m[BetweenGroup::MID]] = {Node::BETWEEN, 0, 0, {}, m[BetweenGroup::FIRST], m[BetweenGroup::SECOND]};
        } else {
            throw runtime_error("unmatched line: " + line);
        }
    }

    cout << "Node: SHOVEL" << " between " << nodes.at("SHOVEL").first << " and " << nodes.at("SHOVEL").second << endl;

    pair<int, int> pos = handleNode("SHOVEL", nodes);
    cout << "SHOVEL Pos " << pos.first << "," << pos.second << endl;

    //FKN is between FSWWJM and X
    pos = handleNode("FKN", nodes);
    cout << "FKN Pos " << pos.first << "," << pos.second << endl;
    pos = handleNode("FSWWJM", nodes);
    cout << "FSWWJM Pos " << pos.first << "," << pos.second << endl;

    cout << "Parsed " << nodes.size() << " nodes" << endl;

    return 0;
}
