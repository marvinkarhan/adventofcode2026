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
    
    int pos = 6;
    int distance = 0;
    int d = 0;
    
    for(const auto& color : sequence) {
        d = (pos + colors[color].second) - 6;
        cout << "(" << pos << " + " << colors[color].second << ") - 6 = " << d << endl;
        if (d<=0) {d=d+6;}
        distance += d;
        cout << "distance " << d << " pos " << pos << endl;
        pos = colors[color].first;
    }
    cout << distance;
    
	return 0;
}