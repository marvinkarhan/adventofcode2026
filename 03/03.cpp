#include <iostream>
#include <vector>
#include <map>
#include <string>
#include "../input.hpp"

using namespace std;

int main(int argc, char** argv)
{
    vector<string> grid;
    for (const string& row : readLines(resolveInput(argc, argv, "03"))) {
        if (!row.empty()) grid.push_back(row);
    }
    cout << "input finished" << endl;

    const size_t rows = grid.size();
    const size_t cols = rows > 0 ? grid[0].size() : 0;

    int squares = 0;
    for (size_t r = 0; r <= (rows+1)/2; ++r) {
        for (size_t c = 0; c <= (cols+1)/2; ++c) {
            if (grid[r][c] == '#') {
                for (size_t d = 1; d+r < rows && d+c < cols; ++d) {
                    if (grid[r+d][c+d] == '#' &&
                        grid[r+d][c] == '#' && grid[r][c+d] == '#'
                    ) {
                        //cout << "r " << r << " c " << c << " r+d " << r+d << " c+d " << c+d << endl;
                        squares++;
                    }
                }
            }
        }
    }
    cout << squares;
    
	return 0;
}