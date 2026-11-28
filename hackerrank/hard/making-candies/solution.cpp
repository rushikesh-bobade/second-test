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

    long long candies = 0;
    long long passes = 0;

    long long machines = m;
    long long workers = w;
    long long price = p;
    long long target = n;

    long long best = (target + machines * workers - 1) /
                     (machines * workers);

    while (passes < best) {

        // Calculate production
        long long production = machines * workers;

        // If we cannot afford an upgrade
        if (candies < price) {
            long long needed = (price - candies + production - 1)
                               / production;

            passes += needed;
            candies += needed * production;
        }

        if (passes >= best) {
            break;
        }

        // Purchase machines or hire workers
        long long buy = candies / price;
        candies %= price;

        long long total = machines + workers + buy;

        machines = total / 2;
        workers = total - machines;

        // Produce candies for the next pass
        passes++;
        candies += machines * workers;

        // Calculate remaining passes
        long long remaining = (target > candies)
                              ? (target - candies)
                              : 0;

        production = machines * workers;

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
