#include "../input.hpp"
#include <algorithm>
#include <iostream>
#include <map>
#include <ostream>
#include <string>
#include <vector>

using namespace std;

int main(int argc, char **argv) {
  vector<int> ids;
  for (const string &line : readLines(resolveInput(argc, argv, "01"))) {
    if (!line.empty())
      ids.push_back(stoi(line));
  }

  map<int, int> lengths = {};

  for (int i = 0; i < ids.size(); i++) {
    if (!lengths[ids[i]]) {
      lengths[ids[i]] = 0;
    }
    lengths[ids[i]]++;
  }

  vector<pair<int, int>> top3(min<size_t>(3, lengths.size()));

  // version 1
  partial_sort_copy(
      lengths.begin(), lengths.end(), top3.begin(), top3.end(),
      [](const auto &a, const auto &b) { return a.second > b.second; });
  // version 2
  partial_sort_copy(
      lengths.begin(), lengths.end(), top3.begin(), top3.end(),
      [](const auto &a, const auto &b) { return a.second < b.second; });

  int product = 1;
  for (const auto &pair : top3) {
    cout << pair.first << ": " << pair.second << endl;
    product *= pair.first;
  }

  cout << product << endl;

  return 0;
}