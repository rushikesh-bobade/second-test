# LAPIN - Rating 1159

![Difficulty](https://img.shields.io/badge/Difficulty-Easy-green)

## Problem

### Lapindromes

 *Lapindrome*  is defined as a string which when split in the middle, gives two halves having the same characters and same frequency of each character. If there are odd number of characters in the string, we ignore the middle character and check for lapindrome. For example  ***gaga**  *is a lapindrome, since the two halves  ***ga***  and  ***ga**  *have the same characters with same frequency. Also,  ***abccab***,  ***rotor**  *and  ***xyzxy***  are a few examples of lapindromes. Note that  ***abbaab** * is NOT a lapindrome. The two halves contain the same characters but their frequencies do not match.
Your task is simple. Given a string, you need to tell if it is a lapindrome.

### Input:
First line of input contains a single integer  **T**, the number of test cases.
Each test is a single line containing a string  **S**  composed of only lowercase English alphabet.

### Output:
For each test case, output on a separate line: "YES" if the string is a lapindrome and "NO" if it is not.

### Constraints:
- 1 ≤ T ≤ 100
- 2 ≤ |S| ≤ 1000, where |S| denotes the length of S
### Sample 1:
Input
Output

```
6
gaga
abcde
rotor
xyzxy
abbaab
ababc
```

```
YES
NO
YES
YES
NO
NO
```

## Solution

**Language:** c_cpp  
**Runtime:** 0.00 s  
**Memory:** N/A  
**Submitted:** 2026-11-28T13:01:02.937Z  

```c_cpp

#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;

    while (t--) {
        string s;
        cin >> s;

        int n = s.length();
        int freq[26] = {0};

        // Count characters in the left half
        for (int i = 0; i < n / 2; i++) {
            freq[s[i] - 'a']++;
        }

        // Subtract characters in the right half
        for (int i = (n + 1) / 2; i < n; i++) {
            freq[s[i] - 'a']--;
        }

        bool isLapindrome = true;

        // Check whether all frequencies are zero
        for (int i = 0; i < 26; i++) {
            if (freq[i] != 0) {
                isLapindrome = false;
                break;
            }
        }

        cout << (isLapindrome ? "YES" : "NO") << '\n';
    }

    return 0;
}

```

---

[View on CodeChef](https://www.codechef.com/problems/LAPIN)