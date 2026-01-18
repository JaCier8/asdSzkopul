#include<iostream>
#include<vector>
#include<algorithm>
#include <climits>
using namespace std;

long kosztPrzejsciaKrotkiejSciezki(int n,const vector<int> &dane) { // TODO lepiej zaimplementować dpka żeby przyjmował początek
    long dp[11] {};
    dp[0] = 0;
    for (int i = 1; i <= n; i++) {
        if (binary_search(dane.begin(), dane.end(), i))
            dp[i] = LONG_MAX;
        else {
            long small = dp[i-1] != LONG_MAX ? dp[i-1] + 1 : LONG_MAX;
            long med = LONG_MAX;
            long big = LONG_MAX;
            if (i-5 >= 0){
                med = dp[i-5] != LONG_MAX ? dp[i-5] + 10 : LONG_MAX;
            }
            if (i-10 >= 0) {
                big = dp[i-10] != LONG_MAX ? dp[i-10] + 100 : LONG_MAX;
            }
            dp[i] = min({small,med,big});
        }
    }
    return  dp[n];
}

long kosztDojsciaOdDo(int pocz, int kon, const vector<int> &dane) {

    // Twrozymy wektor od miejsca 9 miejsc przed pułapką lub od startu
    int dpPocz, n;
    if (pocz > 8) {
        n = kon - pocz + 1 + 9;
        dpPocz = 9;
    }
    else {
        n = kon-pocz + 1 + 9;
        dpPocz = 9;
    }
    vector<long> dp(n);
    for (int i = 0;i < dpPocz-pocz; i++) dp[i] = LONG_MAX;
    // Wypełniamy miejsca przed początkiem wartościami ujemnymi odnośnie do dpPocz
    int j = 0;
    for (int i = dpPocz; i >= 0; i--) dp[i] = j--;
    // Idziemy prostym dpkiem
    for (int i = dpPocz+1; i < n; i++) {
        if (binary_search(dane.begin(), dane.end(), i+pocz-dpPocz))
            dp[i] = LONG_MAX;
        else {
            long small = dp[i-1] != LONG_MAX ? dp[i-1] + 1 : LONG_MAX;
            long med = LONG_MAX;
            long big = LONG_MAX;
            if (i-5 >= 0){
                med = dp[i-5] != LONG_MAX ? dp[i-5] + 10 : LONG_MAX;
            }
            if (i-10 >= 0) {
                big = dp[i-10] != LONG_MAX ? dp[i-10] + 100 : LONG_MAX;
            }
            dp[i] = min({small,med,big});
        }
    }
    return dp[n-1] == LONG_MAX ? -1 : dp[n-1];
}

long bajtozaur(int n, int m, const vector<int> &dane) {
    // Sprawdzamy krótkie przypadki
    if (m == 0) return n;
    if (m == 1) {
        if (n < 5 || dane[0] == n) return -1;
        return n+5;
    }

    // Teraz będziemy iść aż do momentu że będą dwie pułapki oddalone o niewięcej niż 20
    int l = dane[0];
    int p = dane[1];
    int pozycja = l-1;
    int pulapki = 2;
    long koszt = l-1;

    while (pozycja < n) {
        while (p-l > 20 && pulapki < m) {
            int temp = l;
            l = p;
            p = dane[pulapki++];
            koszt += l-pozycja - 1;
            if (temp > pozycja) koszt+=5;
            pozycja = l-1;
        }
        // Szuakmy teraz kolejnego spokojnego fragmentu
        while (p-l <= 20 && pulapki < m) {
            l = p;
            p = dane[pulapki++];
        }
        // Sprawdzamy czy doszliśmy do końca, jeśli tak to idziemy dpkiem do końca
        if (pulapki == m) {
            if (p + 20 > n) {
                long wynik = kosztDojsciaOdDo(pozycja, n, dane);
                if (wynik == -1) return -1;
                koszt += wynik;
                pozycja = n;
            }
            else {
                long wynik = kosztDojsciaOdDo(pozycja,p+20,dane);
                if (wynik == -1) return -1;
                koszt += wynik;
                koszt += n - (p+20);
                pozycja = n;
            }
        }
        // Jeśli nie to idziemy dpkiem do koljenj spokojnej pułapki
        else {
            long wynik = kosztDojsciaOdDo(pozycja, l+9, dane);
            if (wynik == -1) return -1;
            koszt += wynik;
            pozycja = l+9;
        }
    }
    return koszt;
}

int wczytywanieDanych(vector<int> &v) {
    int n, m;
    cin >> n >> m;

    for (int i = 0; i < m; i++) {
        int x;
        cin >> x;
        v.push_back(x);
    }
    return n;
}


int main() {
    vector<int> dane;
    int n = wczytywanieDanych(dane);
    cout << bajtozaur(n,dane.size(),dane);
    return 0;
}