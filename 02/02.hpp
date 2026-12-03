#include <iostream>
#include <vector>
#include <map>

using namespace std;

int main()
{
    string sequence;
    cin >> sequence;
    
    map<char, pair<int, int>> colors = { 
        {'r', {6, 0}}, 
        {'o', {5, 1}}, 
        {'y', {4, 2}}, 
        {'g', {3, 3}}, 
        {'b', {2, 4}}, 
        {'v', {1, 5}} 
    };
    
    cout << colors[sequence.at(0)].first;
    
	return 0;
}