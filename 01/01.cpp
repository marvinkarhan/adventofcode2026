#include <iostream>
#include <vector>
#include <map>

using namespace std;

int main()
{

	vector<int> ids= {
		57,
		57,
		55,
		57,
		76,
		78,
		57,
		45,
		43,
		78,
		43,
		76,
		43,
		78,
		57,
		45,
		57,
		76,
		43,
		43,
		76
	};
	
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