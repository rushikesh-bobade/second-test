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
    using ll = __int128_t;

    ll machines = m;
    ll workers = w;
    ll price = p;
    ll target = n;

    ll candies = 0;
    ll passes = 0;

    auto ceilDiv = [](ll a, ll b) -> ll {
        return a / b + (a % b != 0);
    };

    ll production = machines * workers;
    ll best = ceilDiv(target, production);

    while (passes < best) {

        production = machines * workers;

        // If candies are insufficient, wait for more production
        if (candies < price) {
            ll needed = ceilDiv(price - candies, production);

            // Check whether waiting is already better
            ll remaining = ceilDiv(
                target - candies, production
            );

            if (needed >= best - passes ||
                remaining <= needed) {
                break;
            }

            candies += needed * production;
            passes += needed;
        }

        // Purchase maximum possible upgrades
        ll buy = candies / price;
        candies %= price;

        // Balance machines and workers
        if (machines > workers) {
            ll diff = machines - workers;
            ll change = min(buy, diff);

            workers += change;
            buy -= change;
        } else {
            ll diff = workers - machines;
            ll change = min(buy, diff);

            machines += change;
            buy -= change;
        }

        machines += buy / 2;
        workers += buy - buy / 2;

        // One more production pass
        passes++;

        production = machines * workers;
        candies += production;

        // Update best answer
        ll remaining = target > candies
                       ? target - candies
                       : 0;

        ll extra = ceilDiv(remaining, production);

        best = min(best, passes + extra);
    }

    return (long)best;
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
