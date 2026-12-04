
#include <iostream>
#include <vector>
#include <map>

using namespace std;

bool getLen(string sequence) {
    cout << sequence << endl;
    size_t first = sequence.find_first_not_of('?');
    size_t last  = sequence.find_last_not_of('?');
    
    int index = first;
    int len = 1;
    
    while(first + len < last) {
        string testSeq = sequence.substr(first, len);
        int rep = 1;
        while (first+len*rep < last) {
            size_t i = 0;
            while(i < len) {
                char test = sequence[first+len*rep+i];
                cout << "test " << test << " testSeq " << testSeq[i] << endl;
                if (test != '?' && test != testSeq[i]) {
                    break;
                }
                i++;
            }
            cout << "i " << i << " len " << len << endl;
            rep++;
        }
        if (i >= len) {
            cout << "found size: " << len << endl;
            return true;
        }
        len++;
    }
    return false;
}

int main()
{
    string sequence = "??bg?v??";
    
    getLen(sequence);
    
	return 0;
}