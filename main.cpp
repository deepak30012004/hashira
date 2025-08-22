#include <bits/stdc++.h>
using namespace std;

// Decode value string in given base
long long decodeValue(const string &value, int base) {
    long long result = 0;
    for (char c : value) {
        int digit;
        if (isdigit(c))
            digit = c - '0';
        else if (isalpha(c))
            digit = tolower(c) - 'a' + 10; // supports base > 10
        else
            continue;
        result = result * base + digit;
    }
    return result;
}

// Function to compute secret (c) using Lagrange interpolation at x = 0
long long lagrangeInterpolation(const vector<pair<long long, long long>> &points, int k) {
    long double secret = 0.0;

    for (int i = 0; i < k; i++) {
        long double xi = points[i].first;
        long double yi = points[i].second;

        long double term = yi;
        for (int j = 0; j < k; j++) {
            if (i != j) {
                long double xj = points[j].first;
                term *= (0 - xj) / (xi - xj); // evaluating at x = 0
            }
        }
        secret += term;
    }
    return llround(secret); // round to nearest integer
}

int main() {
    ifstream inFile("input.json");
    if (!inFile) {
        cerr << "Error opening input.json" << endl;
        return 1;
    }

    string line;
    int n = 0, k = 0;
    map<int, pair<int, string>> roots; // x -> (base, value)

    // Parse file manually
    while (getline(inFile, line)) {
        // Remove spaces
        line.erase(remove_if(line.begin(), line.end(), ::isspace), line.end());

        // Parse n and k
        if (line.find("\"n\"") != string::npos) {
            int pos = line.find(":");
            n = stoi(line.substr(pos + 1));
        }
        if (line.find("\"k\"") != string::npos) {
            int pos = line.find(":");
            k = stoi(line.substr(pos + 1));
        }

        // Match "number": {
        regex keyRegex("\"(\\d+)\":\\{");
        smatch match;
        if (regex_search(line, match, keyRegex)) {
            int x = stoi(match[1]); // x value

            string baseLine, valueLine;
            getline(inFile, baseLine);
            getline(inFile, valueLine);

            // Extract base
            baseLine.erase(remove_if(baseLine.begin(), baseLine.end(), ::isspace), baseLine.end());
            int base = stoi(baseLine.substr(baseLine.find(":\"") + 2));

            // Extract value
            valueLine.erase(remove_if(valueLine.begin(), valueLine.end(), ::isspace), valueLine.end());
            string value = valueLine.substr(valueLine.find(":\"") + 2);
            if (!value.empty() && value.back() == '"') value.pop_back();

            roots[x] = {base, value};
        }
    }

    cout << "n = " << n << ", k = " << k << "\n";
    cout << "Decoded (x, y) points:\n";

    vector<pair<long long, long long>> points;
    for (auto &entry : roots) {
        int x = entry.first;
        int base = entry.second.first;
        string valueStr = entry.second.second;
        long long y = decodeValue(valueStr, base);
        cout << "(" << x << ", " << y << ")\n";
        points.push_back({x, y});
    }

    // Only first k points are needed for interpolation
    sort(points.begin(), points.end());
    vector<pair<long long, long long>> subset(points.begin(), points.begin() + k);

    long long secret = lagrangeInterpolation(subset, k);
    cout << "Secret (c) = " << secret << "\n";

    return 0;
}

