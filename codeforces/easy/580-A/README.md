# Kefa and First Steps

![Difficulty](https://img.shields.io/badge/Difficulty-Easy-green) ![Rating](https://img.shields.io/badge/Rating-*900-blue) ![Contest](https://img.shields.io/badge/Contest-Codeforces%20Round%20321%20(Div.%202)-orange)

## Problem

A. Kefa and First Steps
time limit per test2 seconds
memory limit per test256 megabytes

Kefa decided to make some money doing business on the Internet for exactly  *n*  days. He knows that on the  *i* -th day (1 ≤  *i*  ≤  *n*) he makes  *a **i*  money. Kefa loves progress, that's why he wants to know the length of the maximum non-decreasing subsegment in sequence  *a** i*. Let us remind you that the subsegment of the sequence is its continuous fragment. A subsegment of numbers is called non-decreasing if all numbers in it follow in the non-decreasing order.

Help Kefa cope with this task!

Input

The first line contains integer  *n*  (1 ≤  *n*  ≤ 105).

The second line contains  *n*  integers  *a* 1,   *a* 2,  ...,   *a **n*  (1 ≤  *a** i*  ≤ 109).

Output

Print a single integer — the length of the maximum non-decreasing subsegment of sequence  *a*.

Examples
input

```
6
2 2 1 3 4 1

```

output

```
3
```

input

```
3
2 2 9

```

output

```
3
```

Note

In the first test the maximum non-decreasing subsegment is the numbers from the third to the fifth one.

In the second test the maximum non-decreasing subsegment is the numbers from the first to the third one.

## Solution

**Language:** C++  
**Runtime:** N/A  
**Memory:** N/A  
**Submitted:** 2026-11-28T13:36:39.516Z  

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