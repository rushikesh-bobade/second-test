# Making Candies

![Difficulty](https://img.shields.io/badge/Difficulty-Hard-red)

## Problem

Karl loves playing games on social networking sites. His current favorite is *CandyMaker*, where the goal is to make candies. 

Karl just started a level in which he must accumulate $n$ candies starting with $m$ machines and $w$ workers. In a single *pass*, he can make $m \times w$ candies.  After each pass, he can decide whether to spend some of his candies to buy more machines or hire more workers. Buying a machine or hiring a worker costs $p$ units, and there is no limit to the number of machines he can own or workers he can employ.

Karl wants to minimize the number of passes to obtain the required number of candies at the end of a day. Determine that number of passes.

For example, Karl starts with $m = 1$ machine and $w = 2$ workers.  The cost to purchase or hire, $p = 1$ and he needs to accumulate $60$ candies.  He executes the following strategy:  

1.	Make $m \times w = 1 \times 2 = 2$ candies.  Purchase two machines.  
2.	Make $3 \times 2 = 6$ candies.  Purchase $3$ machines and hire $3$ workers.  
3.	Make $6 \times 5 = 30$ candies. Retain all $30$ candies.  
4.  Make $6 \times 5 = 30$ candies. With yesterday's production, Karl has $60$ candies.

It took $4$ passes to make enough candies.  

**Function Description**

Complete the *minimumPasses* function in the editor below.  The function must return a long integer representing the minimum number of passes required.

minimumPasses has the following parameter(s):

- *m*: long integer, the starting number of machines  
- *w*: long integer, the starting number of workers  
- *p*: long integer, the cost of a new hire or a new machine  
- *n*: long integer, the number of candies to produce  

**Input Format**

A single line consisting of four space-separated integers describing the values of $m$,  $w$, $p$, and $n$, the starting number of machines and workers, the cost of a new machine or a new hire, and the the number of candies Karl must accumulate to complete the level.

**Constraints**

* $1 \le m,w,p,n \le 10^{12}$

**Output Format**

Return a long integer denoting the minimum number of passes required to accumulate at least $n$ candies.

## Solution

**Language:** C++  
**Runtime:** 9 ms  
**Memory:** 8.6 MB  
**Submitted:** 2026-11-28T12:52:23.674Z  

```cpp
#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'minimumPasses' function below.
 *
 * The function is expected to return a LONG_INTEGER.
 * The function accepts following parameters:
 *  1. LONG_INTEGER m
 *  2. LONG_INTEGER w
 *  3. LONG_INTEGER p
 *  4. LONG_INTEGER n
 */


long minimumPasses(long m, long w, long p, long n) {
    long long machines = m;
    long long workers = w;
    long long price = p;
    long long target = n;

    long long candies = 0;
    long long passes = 0;

    long long best = (target + machines * workers - 1)
                     / (machines * workers);

    while (passes < best) {

        long long production = machines * workers;

        // Calculate how many passes are needed to afford upgrades
        if (candies < price) {
            long long needed = (price - candies + production - 1)
                               / production;

            passes += needed;
            candies += needed * production;

            if (passes >= best) {
                break;
            }
        }

        // Purchase as many upgrades as possible
        long long buy = candies / price;
        candies %= price;

        // Balance machines and workers
        long long half = buy / 2;

        if (machines < workers) {
            long long diff = workers - machines;
            long long change = min(buy, diff);

            machines += change;
            buy -= change;
        } else {
            long long diff = machines - workers;
            long long change = min(buy, diff);

            workers += change;
            buy -= change;
        }

        machines += buy / 2;
        workers += buy - buy / 2;

        // Complete one pass
        passes++;

        production = machines * workers;
        candies += production;

        // Calculate minimum possible remaining passes
        long long remaining = target > candies
                              ? target - candies
                              : 0;

        long long extra = (remaining + production - 1)
                          / production;

        best = min(best, passes + extra);
    }

    return best;
}


int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    long m = stol(first_multiple_input[0]);

    long w = stol(first_multiple_input[1]);

    long p = stol(first_multiple_input[2]);

    long n = stol(first_multiple_input[3]);

    long result = minimumPasses(m, w, p, n);

    fout << result << "\n";

    fout.close();

    return 0;
}

string ltrim(const string &str) {
    string s(str);

    s.erase(
        s.begin(),
        find_if(s.begin(), s.end(), not1(ptr_fun<int, int>(isspace)))
    );

    return s;
}

string rtrim(const string &str) {
    string s(str);

    s.erase(
        find_if(s.rbegin(), s.rend(), not1(ptr_fun<int, int>(isspace))).base(),
        s.end()
    );

    return s;
}

vector<string> split(const string &str) {
    vector<string> tokens;

    string::size_type start = 0;
    string::size_type end = 0;

    while ((end = str.find(" ", start)) != string::npos) {
        tokens.push_back(str.substr(start, end - start));

        start = end + 1;
    }

    tokens.push_back(str.substr(start));

    return tokens;
}

```

---

[View on HackerRank](https://www.hackerrank.com/challenges/making-candies/problem)