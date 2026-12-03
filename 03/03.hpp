/******************************************************************************

                              Online C++ Compiler.
               Code, Compile, Run and Debug C++ program online.
Write your code in this editor and press "Run" button to compile and execute it.

*******************************************************************************/

#include <iostream>
#include <vector>
#include <map>

using namespace std;

int main()
{
    vector<string> grid;
    for (std::string row; std::getline(std::cin, row) && !row.empty(); ) {
        grid.push_back(std::move(row));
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