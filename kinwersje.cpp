#include <iostream>
#include <vector>

using namespace std;

#define MAX_NUM_SIZE 20'000

#define MODULO 1'000'000'000

struct IntervalTree {
    int tree[80000]{};


    void update(int i, int val, int v, int vmin, int vmax) {
        if (i == vmin && i == vmax) {
            tree[v] = val;
        }
        else {
            int m = (vmin + vmax)/2;
            if (i <= m) {
                update(i, val, v*2, vmin, m);
            }
            else {
                update(i, val, v*2 + 1, m+1, vmax);
            }
            tree[v] = (tree[2 * v] + tree[2 * v + 1]) % MODULO;
        }
    }

    int sum (int l, int r, int v, int vmin, int vmax) {
        if (r < vmin || l > vmax || r < l || vmin > vmax) return 0;
        if (vmin >= l && vmax <= r) {
            return tree[v];
        }
        int m = (vmin + vmax)/2;
        return (sum(l,r,2*v,vmin,m) +
            sum(l,r,2*v + 1, m+1,vmax)) % MODULO;
    }
};

int bruteForce() {
    int n, k;
    int numbers[20'000];
    cin >> n >> k;
    for (int i = 0; i < n; i++) {
        cin >> numbers[i];
    }

    int dp[11][MAX_NUM_SIZE];

    for (int i = 0; i < n; i++) {
        dp[0][i] = 1;
    }

    for (int i = 1; i <= k; i++) {
        for (int j = 0; j < n; j++) {
            int x = numbers[j];
            for (int l = j; l >= 0; l--) {
                if (numbers[l] > x) dp[i][j] = (dp[i][j] + dp[i-1][l]) % MODULO;
            }
        }
    }
    int result = 0;
    for (int i = 0; i < n; i++) {
        result += dp[k-1][i];
        result %= MODULO;
    }
    return result;
}

int kinwersje() {
    int n, k;
    int numbers[20'000];
    cin >> n >> k;
    for (int i = 0; i < n; i++) {
        cin >> numbers[i];
    }

    IntervalTree trees[12];

    for (int i = 0; i < n; i++) {
        int x = numbers[i];
        trees[1].update(x,1,1,1,n);
        for (int j = 2; j <= k; j++) {

            int sum = trees[j - 1].sum(x + 1, n, 1, 1, n);

            if (sum > 0) {
                trees[j].update(x, sum, 1, 1, n);
            }
        }
    }
    return trees[k].tree[1];
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cout << kinwersje();
    return 0;
}
