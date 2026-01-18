#include <algorithm>
#include <iostream>
#include <limits.h>
#include <vector>
using namespace std;
typedef long long ll;

struct Dane {
    vector<int> r;
    vector<int> t;
    int m;
    int n;

    Dane() {
        cin >> n >> m;
        r = vector<int> (n);
        t = vector<int> (n);
        for (int i = 0; i < n; i++) {
            cin >> r[i];
        }
        for (int i = 0; i < n; i++) {
            cin >> t[i];
        }
    }
};

long long roboty(const Dane &d) {
    int m = d.m;
    int n = d.n;
    vector<int> t = d.t;
    vector<int> r = d.r;
    vector<int> tt (3*n);
    for (int i = 0; i < n; i++) {
        tt[i] = t[i];
        tt[n+i] = t[i] - m;
        tt[2*n + i] = t[i] + m;
    }
    sort(tt.begin(), tt.end());
    sort(r.begin(), r.end());

    int max_shift = 2 * n + 2;
    vector<ll> deltas(max_shift, 0);
    // Początkowy wkład każdego robota, bo przy shift = 0,
    // każdy robot będzie już dalej od targetu
    ll pocz_wklad = 0;
    for (ll robot : r) pocz_wklad += robot;
    deltas[0] += pocz_wklad;

    // Liczenie delta_r czyli od którego
    // momentu robot już będzie odejmowany a nie dodawny
    for (int i = 0; i < n; i++) {
        ll robot = r[i];
        auto it = upper_bound(tt.begin(), tt.end(), robot);
        int j = distance(tt.begin(), it);

        int cross_shift = j-i;
        if (cross_shift >= 0 && cross_shift < max_shift) {
            deltas[cross_shift] -= 2LL * robot;
        }
    }
    deltas[2*n + 1] += pocz_wklad;


    // Teraz liczymy delta tt
    for (int j = 0; j < 3*n; j++) {
        int max_deltas_size = deltas.size();
        ll target = (ll)tt[j];

        int min_shift = max(0, j - n + 1);
        int max_shift = min(2*n + 1, j + 1);

        auto it = lower_bound(r.begin(), r.end(), target);
        int i = distance(r.begin(), it);

        int cross_shift = j - i + 1;

        deltas[min_shift] -= tt[j];
        deltas[cross_shift] += 2LL * tt[j];
        deltas[max_shift] -= tt[j];
    }
    // Ostatnie szuaknie po deltas minimalnego kosztu
    ll current_cost = 0;
    ll min_cost = LONG_LONG_MAX;
    for (int s = 0; s <= 2 * n; s++) {
        current_cost += deltas[s];
        if (current_cost < min_cost) {
            min_cost = current_cost;
        }
    }

    return  min_cost;

}

/*
3 10
2 1 3
5 10 2
*/

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cout << roboty(Dane());
    return 0;
}