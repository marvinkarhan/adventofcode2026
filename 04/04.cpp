
#include <iostream>
#include <vector>
#include <map>
#include <string>
#include "../input.hpp"

using namespace std;

bool getLen(string sequence) {
    cout << sequence << endl;
    size_t first = sequence.find_first_not_of('?');
    size_t last  = sequence.find_last_not_of('?');
    cout << "first " << first << " last " << last << endl;
    
    int index = first;
    int len = 1;
    
    while(first + len < last) {
        string testSeq = sequence.substr(first, len);
        cout << "testSeq " << testSeq << endl;
        size_t i = 0;
        bool found = true;
        while (first+len+i < last+1) {
            char ltest = sequence[first+len+i];
            char rtest = testSeq[i%len];
            cout << "ltest " << ltest << " rtest " << rtest << endl;
            if (ltest == '?' || rtest == '?' || ltest == rtest) {
                cout << "i++" << endl;
                i++;
            } else {
                found = false;
                break;
            }
            cout << "i " << i << " len " << len << endl;
        }
        if (found == true) {
            cout << "found size: " << len << endl;
            return true;
        }
        len++;
        cout << "done " << (first + len < last) << endl;
    }
    return false;
}

int main(int argc, char** argv)
{
    string sequence = readFile(resolveInput(argc, argv, "04"));
    
    getLen(sequence);
    
	return 0;
}