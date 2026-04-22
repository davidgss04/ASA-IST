//Grupo tp011
//Afonso Bastos ist1111139
//David Santos ist1107192

#include <iostream>
#include <vector>
#include <functional>
using namespace std;

using u64 = unsigned long long;

struct Node {
    u64 value = 0;
    vector<int> choices;
};

int main() {
    std::ios::sync_with_stdio(0);
    std::cin.tie(0);
    int n;
    cin >> n;
    vector<u64> p(n + 2);
    vector<char> seq(n + 2);
    for (int i = 1; i <= n; ++i) cin >> p[i];
    string s; cin >> s;
    for (int i = 1; i <= n; ++i) seq[i] = s[i-1];

    static constexpr u64 afinity[4][4] = {
        //P  N  A  B
        { 1, 3, 1, 3 }, // P
        { 5, 1, 0, 1 }, // N
        { 0, 1, 0, 4 }, // A
        { 1, 3, 2, 3 }  // B
    };
    
    int class_id[256];
    fill(begin(class_id), end(class_id), -1);
    class_id['P'] = 0; class_id['N'] = 1; class_id['A'] = 2; class_id['B'] = 3;

    
    u64 af[4][4];
    for (int a = 0; a < 4; ++a)
        for (int b = 0; b < 4; ++b)
            af[a][b] = afinity[a][b];
    
    vector<vector<Node>> dp(n + 2, vector<Node>(n + 2));
    
    for (int i = 0; i <= n+1; ++i)
        for (int j = 0; j <= n+1; ++j)
            dp[i][j].choices.reserve(2);

    vector<vector<u64>> left_aff(n + 2, vector<u64>(n + 2, 0));
    vector<vector<u64>> right_aff(n + 2, vector<u64>(n + 2, 0));

    for (int i = 0; i <= n; ++i) {
        for (int k = 1; k <= n; ++k) {
            if (i == 0) left_aff[i][k] = 1;
            else {
                int ci = class_id[(unsigned char)seq[i]];
                int ck = class_id[(unsigned char)seq[k]];
                left_aff[i][k] = p[i] * af[ci][ck];
            }
        }
    }
    for (int k = 1; k <= n; ++k) {
        for (int j = 1; j <= n + 1; ++j) {
            if (j == n + 1) right_aff[k][j] = 1;
            else {
                int ck = class_id[(unsigned char)seq[k]];
                int cj = class_id[(unsigned char)seq[j]];
                right_aff[k][j] = p[j] * af[ck][cj];
            }
        }
    }

    // Dynamic Programming
    for (int len = 1; len <= n + 1; ++len) {
        for (int i = 0, j = i + len; j <= n + 1; ++i, ++j) {
            if (j == i + 1) {
                dp[i][j].value = 0;
                dp[i][j].choices.clear();
                continue;
            }
            u64 best = 0;
            auto &choices = dp[i][j].choices;
            choices.clear();

            for (int k = i+1; k < j; ++k) {
                // left_aff[i][k] is P_left * Af(C_left, C_k) or 1 if left is terminal
                // right_aff[k][j] is P_right * Af(C_k, C_right) or 1 if right is terminal
                u64 left  = left_aff[i][k];
                u64 right = right_aff[k][j];
                // E = P_k * (left + right)
                u64 energy = p[k] * (left + right);
                u64 current = dp[i][k].value + energy + dp[k][j].value;

                if (current > best) {
                    best = current;
                    choices.clear();
                    choices.push_back(k);
                } else if (current == best) {
                    choices.push_back(k);
                }
            }

            dp[i][j].value = best;
        }
    }
    cout << dp[0][n+1].value << '\n';

    // Backtracking to obtain lexicographically smallest sequence
    vector<vector<char>> vizited(n + 2, vector<char>(n + 2, 0));
    vector<vector<vector<int>>> store(n + 2, vector<vector<int>>(n + 2));

    function<const vector<int>&(int,int)> backtrack = [&](int i, int j) -> const vector<int>& {
        if (j == i + 1) {
            static const vector<int> empty_vec;
            return empty_vec;
        }
        if (vizited[i][j]) return store[i][j];
        vizited[i][j] = 1;

        vector<int> best_seq;
        bool initialized = false;

        for (int k : dp[i][j].choices) {
            const vector<int> &left = backtrack(i, k);
            const vector<int> &right = backtrack(k, j);

            vector<int> candidate;
            candidate.reserve(left.size() + right.size() + 1);
            candidate.insert(candidate.end(), left.begin(), left.end());
            candidate.insert(candidate.end(), right.begin(), right.end());
            candidate.push_back(k);

            if (!initialized || candidate < best_seq) {
                best_seq.swap(candidate);
                initialized = true;
            }
        }

        store[i][j] = std::move(best_seq);
        return store[i][j];
    };

    const vector<int> &sequence = backtrack(0, n+1);

    for (int q = 0; q < n; q++) {
        if (q == n - 1) {cout << sequence[q];}
        else {cout << sequence[q] << ' ';}
    }
    cout << '\n';
    return 0;
}