#include "../input.hpp"
#include <iostream>
#include <map>
#include <string>
#include <vector>


using namespace std;

int main(int argc, char **argv) {
    vector<string> grid;
    for (const string &row : readLines(resolveInput(argc, argv, "03"))) {
        if (!row.empty())
            grid.push_back(row);
    }
    cout << "input finished" << endl;

    const size_t rows = grid.size();
    const size_t cols = rows > 0 ? grid[0].size() : 0;

    // Problem 1
    // int squares = 0;
    // for (size_t r = 0; r < rows; ++r) {
    //     for (size_t c = 0; c < cols; ++c) {
    //         if (grid[r][c] == '#') {
    //             for (size_t d = 1; d+r < rows && d+c < cols; ++d) {
    //                 if (grid[r+d][c+d] == '#' &&
    //                     grid[r+d][c] == '#' && grid[r][c+d] == '#'
    //                 ) {
    //                     // cout << "r " << r << " c " << c << " r+d " << r+d << " c+d " << c+d << endl;
    //                     squares++;
    //                 }
    //             }
    //         }
    //     }
    // }
    // cout << squares;

    // Problem 2
    int squares = 0;
    vector<pair<int, int>> trees;
    for (int r = 0; r < (int)rows; ++r)
        for (int c = 0; c < (int)cols; ++c)
            if (grid[r][c] == '#')
                trees.push_back({r, c});
    for (auto [r, c] : trees) {
        for (auto [r2, c2] : trees) {
            int dr = r2 - r, dc = c2 - c;
            if (dr == 0 && dc == 0)
                continue;
            int r3 = r + dc, c3 = c - dr;
            int r4 = r2 + dc, c4 = c2 - dr;
            if (r3 >= 0 && r3 < (int)rows && c3 >= 0 && c3 < (int)cols &&
                r4 >= 0 && r4 < (int)rows && c4 >= 0 && c4 < (int)cols &&
                grid[r3][c3] == '#' && grid[r4][c4] == '#')
                squares++;
        }
    }
    cout << squares / 4;

    return 0;
}