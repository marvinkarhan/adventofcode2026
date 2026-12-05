#include "../input.hpp"
#include <iostream>
#include <map>
#include <string>

using namespace std;

map<char, pair<int, int>> colors = {
    {'r', {6, 0}},
    {'o', {5, 1}},
    {'y', {4, 2}},
    {'g', {3, 3}},
    {'b', {2, 4}},
    {'v', {1, 5}}};

int getDistance(int pos, int colorDistance) {
    int d = (pos + colorDistance) - 6;
    // cout << "(" << pos << " + " << colorDistance << ") - 6 = " << d << endl;
    if (d <= 0) {
        d = d + 6;
    }
    return d;
}

pair<char, int> getFurthestColor(char at, map<char, int> available) {
    pair<char, int> furthestColor = {'x', 0};
    for (const auto &color : colors) {
        if (available[color.first] > 0) {
            // cout << " color.second.second " << color.second.second << endl;
            int d = getDistance(colors[at].first, color.second.second);
            // cout << "at " << at << " to " << color.first << " distance " << d << endl;
            if (d > furthestColor.second) {
                furthestColor = {color.first, d};
            }
        }
    }

    return furthestColor;
}

int main(int argc, char **argv) {
    string sequence = readFile(resolveInput(argc, argv, "02"));

    int pos = 6;
    int distance = 0;
    int d = 0;

    // Problem 1
    // for (const auto &color : sequence) {
    //   d = getDistance(pos, colors[color].second);
    //   distance += d;
    //   // cout << "distance " << d << " pos " << pos << endl;
    //   pos = colors[color].first;
    // }

    // Problem 2
    map<char, int> counts = {};

    for (const auto &color : sequence) {
        counts[color]++;
    }

    char at = 'r';

    auto furthestColor = getFurthestColor(at, counts);
    while (furthestColor.first != 'x') {
        cout << "furthestColor " << furthestColor.first << " comming from " << at << endl;
        d = getDistance(colors[at].first, colors[furthestColor.first].second);

        cout << "distance " << d << " pos " << colors[at].first << endl;
        distance += d + 6 * (counts[furthestColor.first] - 1);

        counts[furthestColor.first] = 0;
        at = furthestColor.first;
        furthestColor = getFurthestColor(at, counts);
    }

    cout << distance;

    return 0;
}