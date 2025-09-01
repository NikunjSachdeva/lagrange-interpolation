import json
import sys
from fractions import Fraction

def main():
    with open("sample1.json", "r") as f:
        data = json.load(f)
    k = data['keys']['k']
    points = []
    for key in data:
        if key == 'keys':
            continue
        x = int(key)
        base_str = data[key]['base']
        value_str = data[key]['value']
        base = int(base_str)
        y = int(value_str, base)
        points.append((x, y))
        
    points.sort(key=lambda p: p[0])
    if len(points) > k:
        points = points[:k]
        
    n_points = len(points)
    constant = Fraction(0)
    for i in range(n_points):
        xi, yi = points[i]
        numerator = 1
        denominator = 1
        for j in range(n_points):
            if i == j:
                continue
            xj = points[j][0]
            numerator *= -xj
            denominator *= (xi - xj)
        constant += yi * Fraction(numerator, denominator)
        
    print(int(constant))

if __name__ == '__main__':
    main()