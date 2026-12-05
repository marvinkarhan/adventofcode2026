#include <iostream>
#include <vector>
#include <map>
#include <string>
#include "../input.hpp"

using namespace std;

int main(int argc, char** argv)
{
	vector<int> ids;
	for (const string& line : readLines(resolveInput(argc, argv, "01"))) {
		if (!line.empty()) ids.push_back(stoi(line));
	}
	
	map<int,int> lengths= {};
	
	for(int i = 0; i < ids.size(); i++) {
	    if (!lengths[ids[i]]) {
	        lengths[ids[i]] = 0;
	    }
	    lengths[ids[i]]++;
	}
	
    for (const auto& pair : lengths) {
        cout << pair.first << ": " << pair.second << endl;
    }

	return 0;
}