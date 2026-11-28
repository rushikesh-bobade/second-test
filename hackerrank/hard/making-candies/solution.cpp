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
