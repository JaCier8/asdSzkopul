#include <iostream>
#include <sstream>
#include <vector>
#include <algorithm>

using namespace std;

int wczytywanieDanych(vector<long> &v) {
    int n, k;
    cin >> n >> k;

    for (int i = 0; i < n; i++) {
        long x;
        cin >> x;
        v.push_back(x);
    }
    return k;
}


long znajdzNajlepszyWyborKorali(int k ,const vector<long>& dane) {
    int n = dane.size();
    int lengthDP = k*2 + 1;
    vector<vector<long>> dp(2, vector<long>(lengthDP,0));
    int kol = 0;
    for (int i = 0; i < n; i++) {
        dp[kol][0] = *max_element(dp[!kol].begin(), dp[!kol].begin() + k);
        for (int j = 1; j < k; j++) {
            dp[kol][j] = dp[!kol][j-1] + dane[i];
        }
        dp[kol][k] = *max_element(dp[!kol].begin() + k, dp[!kol].end());
        for (int j = k+1; j < lengthDP-1; j++) {
            dp[kol][j] = dp[!kol][j-1] + dane[i];
        }
        dp[kol][lengthDP-1] = dp[!kol][k-1] + dane[i];
        kol = !kol;
    }
    return *max_element(dp[!kol].begin(), dp[!kol].end());
}

int main() {
    vector<long> korale;
    int k = wczytywanieDanych(korale);
    cout << znajdzNajlepszyWyborKorali(k, korale);
    return 0;
}

