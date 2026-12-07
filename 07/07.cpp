#include "../input.hpp"
#include <iostream>
#include <map>
#include <regex>
#include <stdexcept>
#include <string>
#include <variant>

using namespace std;

// delta regex
// FG is -199,-31 from GTVN
// BRKM is +140,+41 from GBSB
struct DeltaGroup {
    enum { TARGET = 1, DX, DY, FROM };
};
const regex delta_re(R"(([A-Z]+).*?([-+]\d+),([-+]\d+).*?([A-Z]+))");

// pos regex
// DFN is at 11974,11308
struct PosGroup {
    enum { NODE = 1, X, Y };
};
const regex pos_re(R"(([A-Z]+).*?(\d+),(\d+))");

// between regex
// VM is between VKMW and MRQDJ
// CV is between PQFVG and DFRDMF
// WNBDVJ is between RBTK and KWB
// SH is between BVGHN and WVK
struct BetweenGroup {
    enum { MID = 1, FIRST, SECOND };
};
const regex between_re(R"(([A-Z]+) is between ([A-Z]+) and ([A-Z]+))");

struct Delta {
    int dx;
    int dy;
    string from;
};

struct Pos {
    int x;
    int y;
};

struct Between {
    string first;
    string second;
};

using NodeInfo = variant<Delta, Pos, Between>;

template <class... Ts>
struct overloaded : Ts... {
    using Ts::operator()...;
};
template <class... Ts>
overloaded(Ts...) -> overloaded<Ts...>;

int main(int argc, char **argv) {
    map<string, NodeInfo> nodes;

    for (const string &line : readLines(resolveInput(argc, argv, "07"))) {
        if (line.empty())
            continue;

        smatch m;
        if (regex_match(line, m, delta_re)) {
            nodes[m[DeltaGroup::TARGET]] = Delta{
                stoi(m[DeltaGroup::DX]),
                stoi(m[DeltaGroup::DY]),
                m[DeltaGroup::FROM],
            };
        } else if (regex_match(line, m, pos_re)) {
            nodes[m[PosGroup::NODE]] = Pos{
                stoi(m[PosGroup::X]),
                stoi(m[PosGroup::Y]),
            };
        } else if (regex_match(line, m, between_re)) {
            nodes[m[BetweenGroup::MID]] = Between{
                m[BetweenGroup::FIRST],
                m[BetweenGroup::SECOND],
            };
        } else {
            throw runtime_error("unmatched line: " + line);
        }
    }

    cout << "Parsed " << nodes.size() << " nodes" << endl;

    return 0;
}
