#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>
#include <fstream>
#include <nlohmann/json.hpp>

using namespace std;
using json = nlohmann::json;

long long gcd(long long a, long long b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

class Fraction {
public:
    long long num;
    long long den;
    Fraction() : num(0), den(1) {}
    Fraction(long long n, long long d) {
        if (d == 0) {
            num = 0;
            den = 1;
        } else {
            if (d < 0) {
                n = -n;
                d = -d;
            }
            long long g = gcd(std::abs(n), std::abs(d));
            num = n / g;
            den = d / g;
        }
    }
    Fraction operator+(const Fraction& other) const {
        long long new_num = num * other.den + other.num * den;
        long long new_den = den * other.den;
        return Fraction(new_num, new_den);
    }
    Fraction operator*(const Fraction& other) const {
        return Fraction(num * other.num, den * other.den);
    }
};

int main() {
    // Open JSON file
    std::ifstream file("sample.json");  
    if (!file.is_open()) {
        std::cerr << "Could not open file!" << std::endl;
        return 1;
    }

    json data;
    file >> data;   // parse JSON from file

    int k = data["keys"]["k"];
    vector<pair<long long, long long>> points;

    // Extract points
    for (auto it = data.begin(); it != data.end(); ++it) {
        if (it.key() == "keys") continue;
        long long x = stoll(it.key());
        string base_str = it.value()["base"];
        string value_str = it.value()["value"];
        int base = stoi(base_str);
        long long y = stoll(value_str, nullptr, base); // convert baseN → decimal
        points.push_back({x, y});
    }

    // Sort by x and keep first k points
    sort(points.begin(), points.end());
    if (points.size() > k) {
        points.resize(k);
    }

    // Lagrange interpolation to find constant term
    Fraction constant(0, 1);
    for (int i = 0; i < k; i++) {
        Fraction term(points[i].second, 1);
        for (int j = 0; j < k; j++) {
            if (i == j) continue;
            term = term * Fraction(-points[j].first, points[i].first - points[j].first);
        }
        constant = constant + term;
    }

    cout << constant.num << endl;  // print constant term
    return 0;
}
