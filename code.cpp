#include <bits/stdc++.h>
#include "json.hpp"   
using namespace std;
using json = nlohmann::json;

long long decodeValue(const string &val, int base) {
    long long num = 0;
    for (char ch : val) {
        int digit;
        if (isdigit(ch)) digit = ch - '0';
        else if (isalpha(ch)) digit = toupper(ch) - 'A' + 10;
        else throw runtime_error("Invalid digit in value string");
        if (digit >= base) throw runtime_error("Digit not valid for base");
        num = num * base + digit;
    }
    return num;
}


long double findConstant(const vector<pair<int,long long>> &points, int k) {
    long double c = 0;
    for (int i = 0; i < k; i++) {
        long double term = points[i].second;
        for (int j = 0; j < k; j++) {
            if (i == j) continue;
            term *= (0.0 - points[j].first) / (points[i].first - points[j].first);
        }
        c += term;
    }
    return c;
}

int main() {
    ifstream in("testcases.json");
    if (!in) {
        cerr << "Could not open testcases.json\n";
        return 1;
    }
    json allTests;
    in >> allTests;

    int tcase = 1;
    for (auto &tc : allTests) {
        int n = tc["keys"]["n"];
        int k = tc["keys"]["k"];

        vector<pair<int,long long>> points;
        for (auto &item : tc.items()) {
            if (item.key() == "keys") continue;
            int x = stoi(item.key());
            int base = stoi(item.value()["base"].get<string>());
            string val = item.value()["value"];
            long long y = decodeValue(val, base);
            points.push_back({x, y});
        }
        sort(points.begin(), points.end());

        cout << "Test case " << tcase++ << ":\n";
        for (auto &p : points) {
            cout << "  x=" << p.first << " y=" << p.second << "\n";
        }

        vector<pair<int,long long>> used(points.begin(), points.begin()+k);
        long double c = findConstant(used, k);
        cout << "Secret constant c = " << llround(c) << "\n\n";
    }
}
