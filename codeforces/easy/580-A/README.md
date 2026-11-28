# Kefa and First Steps

![Difficulty](https://img.shields.io/badge/Difficulty-Easy-green) ![Rating](https://img.shields.io/badge/Rating-*900-blue) ![Contest](https://img.shields.io/badge/Contest-Codeforces%20Round%20321%20(Div.%202)-orange)

## Problem

_Description not available._

## Solution

**Language:** C++  
**Runtime:** N/A  
**Memory:** N/A  
**Submitted:** 2026-11-28T13:36:41.929Z  

```cpp

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<long long> a(n);

    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    int current = 1;
    int answer = 1;

    for (int i = 1; i < n; i++) {
        if (a[i] >= a[i - 1]) {
            current++;
        } else {
            current = 1;
        }

        answer = max(answer, current);
    }

    cout << answer << '\n';

    return 0;
}

```

---

[View on Codeforces](https://codeforces.com/problemset/submit)